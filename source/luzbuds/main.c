/* LuzBuds v2.0 - gerenciador Galaxy Buds2 (SM-R177) p/ iPod touch 4 / iOS 6.
 * UI completa + protocolo SPP Samsung implementado (buds_protocol.h).
 * HONESTIDADE: o canal RFCOMM/SPP via BluetoothManager privado ainda nao
 * foi provado neste aparelho. Sem canal aberto, a UI mostra desconectado,
 * nao inventa bateria/estado e os comandos nao sao fingidos: ficam
 * registrados no log. O botao Diagnosticar despeja TODOS os seletores de
 * BluetoothManager/BluetoothDevice para a proxima iteracao.
 * Alertas de bateria fraca (esquerdo/direito/caixa separados) so disparam
 * a partir de leituras reais recebidas pelo SPP.
 */
#include "buds_protocol.h"

typedef unsigned int uint32_t;
typedef unsigned long size_t;
typedef __builtin_va_list va_list;
typedef float CGFloat;

int snprintf(char *, size_t, const char *, ...);
int vsnprintf(char *, size_t, const char *, va_list);
void *dlopen(const char *, int);
void *dlsym(void *, const char *);
char *dlerror(void);
size_t strlen(const char *);
int strcmp(const char *, const char *);
void *memcpy(void *, const void *, size_t);
void *memset(void *, int, size_t);
void free(void *);
int mkdir(const char *, int);
long time(long *);
typedef struct FILE FILE;
FILE *fopen(const char *, const char *);
size_t fwrite(const void *, size_t, size_t, FILE *);
int fclose(FILE *);

typedef void *id;
typedef void *SEL;
typedef void *Class;
typedef void *Method;
extern id objc_msgSend(id, SEL, ...);
extern Class objc_getClass(const char *);
extern SEL sel_registerName(const char *);
extern Class objc_allocateClassPair(Class, const char *, size_t);
extern void objc_registerClassPair(Class);
extern int class_addMethod(Class, SEL, void *, const char *);
extern Class object_getClass(id);
extern const char *class_getName(Class);
extern Method *class_copyMethodList(Class, unsigned int *);
extern SEL method_getName(Method);
extern const char *sel_getName(SEL);
extern id NSHomeDirectory(void);
extern int UIApplicationMain(int, char **, id, id);

struct Rect { CGFloat x, y, w, h; };
struct Size { CGFloat w, h; };

static id cls(const char *n) { return (id)objc_getClass(n); }
static SEL sel(const char *n) { return sel_registerName(n); }
static id msg(id o, const char *n) { return objc_msgSend(o, sel(n)); }
static id msg1(id o, const char *n, id a) { return objc_msgSend(o, sel(n), a); }
static id str(const char *s) {
    return objc_msgSend(cls("NSString"), sel("stringWithUTF8String:"), s ? s : "");
}
static int responds(id o, const char *n) {
    if (!o) return 0;
    return (int)(long)objc_msgSend(o, sel("respondsToSelector:"), sel(n));
}
static const char *utf8(id o) {
    if (!o || !responds(o, "UTF8String")) return "(null)";
    const char *s = (const char *)objc_msgSend(o, sel("UTF8String"));
    return s ? s : "(null)";
}
static const char *describe(id o) { return o ? utf8(msg(o, "description")) : "(null)"; }
static id color(float r, float g, float b) {
    typedef id (*Fn)(id, SEL, CGFloat, CGFloat, CGFloat, CGFloat);
    return ((Fn)objc_msgSend)(cls("UIColor"), sel("colorWithRed:green:blue:alpha:"),
                              r, g, b, 1.0f);
}
static void set_frame(id v, float x, float y, float w, float h) {
    struct Rect f = {x, y, w, h};
    objc_msgSend(v, sel("setFrame:"), f);
}
static void corner(id v, float r) {
    id layer = msg(v, "layer");
    if (layer && responds(layer, "setCornerRadius:")) {
        typedef void (*Fn)(id, SEL, CGFloat);
        ((Fn)objc_msgSend)(layer, sel("setCornerRadius:"), r);
        objc_msgSend(layer, sel("setMasksToBounds:"), (long)1);
    }
}

/* ---------- log ---------- */
static char log_buf[65536];
static size_t log_len;
static id log_view;
static void logf_(const char *fmt, ...) {
    va_list ap; int n;
    if (log_len >= sizeof(log_buf) - 1) return;
    __builtin_va_start(ap, fmt);
    n = vsnprintf(log_buf + log_len, sizeof(log_buf) - log_len, fmt, ap);
    __builtin_va_end(ap);
    if (n < 0) return;
    log_len += (size_t)n;
    if (log_len >= sizeof(log_buf)) log_len = sizeof(log_buf) - 1;
    log_buf[log_len] = 0;
    if (log_view) objc_msgSend(log_view, sel("setText:"), str(log_buf));
}
static void boot_log(const char *msg) {
    FILE *f;
    mkdir("/var/mobile/Library/LuzBuds", 0755);
    f = fopen("/var/mobile/Library/LuzBuds/boot.log", "a");
    if (!f) f = fopen("/tmp/luzbuds-boot.log", "a");
    if (f) { fwrite(msg, 1, strlen(msg), f); fclose(f); }
}
static void save_log(void) {
    char path[512];
    FILE *f;
    mkdir("/var/mobile/Library/LuzBuds", 0755);
    snprintf(path, sizeof(path), "/var/mobile/Library/LuzBuds/luzbuds-log.txt");
    f = fopen(path, "w");
    if (!f) {
        snprintf(path, sizeof(path), "%s/Documents/luzbuds-log.txt",
                 utf8(NSHomeDirectory()));
        f = fopen(path, "w");
    }
    if (f) { fwrite(log_buf, 1, log_len, f); fclose(f); }
}

/* ---------- estado ---------- */
static BpStatus g_status;
static int g_has_status;
static id g_channel;       /* objeto de canal RFCOMM, se algum abrir */
static id g_device;        /* retido (retain) - listas sao autoreleased */
static id g_all_devices[32];
static int g_all_count;
static id g_candidates[32];
static int g_candidate_count;
static int g_pick_index = -1;
static BpStream g_stream;
static int g_alerts_on = 1;
static int g_thresh_hi = 20, g_thresh_lo = 10;
/* 0=nao avisado, 1=avisou limiar alto, 2=avisou limiar baixo; por componente */
static int g_alerted[3];

static id status_label, batt_label[3], batt_bar[3], noise_label, eq_label;
static id root_view;

static const char *comp_name(int i) {
    return i == 0 ? "esquerdo" : (i == 1 ? "direito" : "caixa");
}
static const char *comp_title(int i) {
    return i == 0 ? "Esquerdo" : (i == 1 ? "Direito" : "Caixa");
}

static void darwin_notify(void) {
    void *cf = dlopen("/System/Library/Frameworks/CoreFoundation.framework/CoreFoundation", 1);
    if (!cf) return;
    typedef void *(*GetFn)(void);
    typedef void (*PostFn)(void *, id, void *, void *, int);
    GetFn get = (GetFn)dlsym(cf, "CFNotificationCenterGetDarwinNotifyCenter");
    PostFn post = (PostFn)dlsym(cf, "CFNotificationCenterPostNotification");
    if (get && post)
        post(get(), str("dev.mqii.luzbuds.stateChanged"), 0, 0, 1);
}

static id num_int(int v) {
    return objc_msgSend(cls("NSNumber"), sel("numberWithInt:"), (long)v);
}
static void write_shared_state(void) {
    id dict = msg(msg(cls("NSMutableDictionary"), "alloc"), "init");
    int batt[3];
    batt[0] = g_has_status ? g_status.battery_left : -1;
    batt[1] = g_has_status ? g_status.battery_right : -1;
    batt[2] = g_has_status ? g_status.battery_case : -1;
    objc_msgSend(dict, sel("setObject:forKey:"), num_int(batt[0]), str("batteryLeft"));
    objc_msgSend(dict, sel("setObject:forKey:"), num_int(batt[1]), str("batteryRight"));
    objc_msgSend(dict, sel("setObject:forKey:"), num_int(batt[2]), str("batteryCase"));
    objc_msgSend(dict, sel("setObject:forKey:"),
                 num_int(g_has_status ? g_status.charging_left : 0), str("chargingLeft"));
    objc_msgSend(dict, sel("setObject:forKey:"),
                 num_int(g_has_status ? g_status.charging_right : 0), str("chargingRight"));
    objc_msgSend(dict, sel("setObject:forKey:"),
                 num_int(g_has_status ? g_status.charging_case : 0), str("chargingCase"));
    objc_msgSend(dict, sel("setObject:forKey:"),
                 num_int(g_channel ? 1 : 0), str("connected"));
    objc_msgSend(dict, sel("setObject:forKey:"),
                 objc_msgSend(cls("NSNumber"), sel("numberWithLongLong:"),
                              (long long)time(0)), str("updatedAt"));
    mkdir("/var/mobile/Library/LuzBuds", 0755);
    objc_msgSend(dict, sel("writeToFile:atomically:"),
                 str("/var/mobile/Library/LuzBuds/state.plist"), (long)1);
    darwin_notify();
}

/* ---------- alertas de bateria fraca ---------- */
static void fire_alert(int comp, int pct) {
    char body[128];
    id notif, app;
    snprintf(body, sizeof(body), "Buds2 %s com bateria fraca: %d%%",
             comp_name(comp), pct);
    logf_("ALERTA: %s\n", body);
    notif = msg(msg(cls("UILocalNotification"), "alloc"), "init");
    if (notif) {
        objc_msgSend(notif, sel("setFireDate:"), msg(cls("NSDate"), "date"));
        objc_msgSend(notif, sel("setAlertBody:"), str(body));
        objc_msgSend(notif, sel("setSoundName:"),
                     str("UILocalNotificationDefaultSoundName"));
        app = msg(cls("UIApplication"), "sharedApplication");
        if (responds(app, "presentLocalNotificationNow:"))
            msg1(app, "presentLocalNotificationNow:", notif);
        else if (responds(app, "scheduleLocalNotification:"))
            msg1(app, "scheduleLocalNotification:", notif);
    }
    if (status_label)
        objc_msgSend(status_label, sel("setText:"), str(body));
}
static void check_battery_alerts(void) {
    int batt[3], i;
    if (!g_alerts_on || !g_has_status) return;
    batt[0] = g_status.battery_left;
    batt[1] = g_status.battery_right;
    batt[2] = g_status.battery_case;
    for (i = 0; i < 3; i++) {
        int pct = batt[i];
        if (pct < 0 || pct > 100) continue;
        if (pct > g_thresh_hi) { g_alerted[i] = 0; continue; }
        if (pct <= g_thresh_lo && g_alerted[i] < 2) {
            g_alerted[i] = 2; fire_alert(i, pct);
        } else if (pct <= g_thresh_hi && g_alerted[i] < 1) {
            g_alerted[i] = 1; fire_alert(i, pct);
        }
    }
}

/* ---------- UI refresh ---------- */
static const char *eq_name(int eq) {
    static const char *names[] = {"Normal", "Reforço de graves", "Suave",
                                  "Dinâmico", "Claro", "Reforço de agudos"};
    return (eq >= 0 && eq <= 5) ? names[eq] : "—";
}
static void refresh_ui(void) {
    char buf[160];
    int batt[3], i;
    if (!status_label) return;
    if (!g_has_status) {
        objc_msgSend(status_label, sel("setText:"),
            str("Aguardando conexão — sem leitura real ainda"));
    } else {
        snprintf(buf, sizeof(buf), "Conectado · leitura real dos Buds2");
        objc_msgSend(status_label, sel("setText:"), str(buf));
    }
    batt[0] = g_has_status ? g_status.battery_left : -1;
    batt[1] = g_has_status ? g_status.battery_right : -1;
    batt[2] = g_has_status ? g_status.battery_case : -1;
    for (i = 0; i < 3; i++) {
        if (batt[i] >= 0 && batt[i] <= 100)
            snprintf(buf, sizeof(buf), "%s: %d%%%s", comp_title(i), batt[i],
                     (i == 0 && g_status.charging_left) ||
                     (i == 1 && g_status.charging_right) ||
                     (i == 2 && g_status.charging_case) ? " (carregando)" : "");
        else
            snprintf(buf, sizeof(buf), "%s: —", comp_title(i));
        objc_msgSend(batt_label[i], sel("setText:"), str(buf));
        if (batt_bar[i]) {
            float w = batt[i] >= 0 ? 2.2f * batt[i] : 0;
            set_frame(batt_bar[i], 16, 0, w, 10);
            objc_msgSend(batt_bar[i], sel("setBackgroundColor:"),
                batt[i] > 20 ? color(0.29f, 0.87f, 0.50f)
                             : (batt[i] > 10 ? color(0.98f, 0.75f, 0.14f)
                                             : color(0.97f, 0.44f, 0.44f)));
        }
    }
    if (noise_label) {
        const char *m = !g_has_status ? "—" :
            g_status.noise_mode == BP_NOISE_ANC ? "ANC ligado" :
            g_status.noise_mode == BP_NOISE_AMBIENT ? "Som ambiente" :
            g_status.noise_mode == BP_NOISE_OFF ? "Desligado" : "—";
        snprintf(buf, sizeof(buf), "Ruído: %s · ambiente nível %d", m,
                 g_has_status && g_status.ambient_volume >= 0
                     ? g_status.ambient_volume + 1 : 0);
        objc_msgSend(noise_label, sel("setText:"), str(buf));
    }
    if (eq_label) {
        snprintf(buf, sizeof(buf), "Equalizador: %s",
                 g_has_status ? eq_name(g_status.equalizer) : "—");
        objc_msgSend(eq_label, sel("setText:"), str(buf));
    }
}

/* ---------- protocolo: recepcao ---------- */
static void on_packet(bp_u8 msg_id, const bp_u8 *payload, int len, void *ctx) {
    (void)ctx;
    logf_("SPP <- msg %d (%d bytes)\n", msg_id, len);
    if (msg_id == BP_MSG_EXTENDED_STATUS || msg_id == BP_MSG_STATUS_UPDATED) {
        BpStatus s;
        bp_parse_status(msg_id, payload, len, &s);
        if (s.valid) {
            if (msg_id == BP_MSG_STATUS_UPDATED && g_has_status) {
                /* status curto nao apaga config conhecida */
                int eq = g_status.equalizer, nm = g_status.noise_mode;
                int av = g_status.ambient_volume, tl = g_status.touch_locked;
                g_status = s;
                g_status.equalizer = eq; g_status.noise_mode = nm;
                g_status.ambient_volume = av; g_status.touch_locked = tl;
            } else g_status = s;
            g_has_status = 1;
            logf_("Bateria L=%d R=%d caixa=%d eq=%d ruido=%d\n",
                  s.battery_left, s.battery_right, s.battery_case,
                  s.equalizer, s.noise_mode);
            refresh_ui();
            write_shared_state();
            check_battery_alerts();
            save_log();
        }
    } else if (msg_id == BP_MSG_ACK && len >= 1) {
        logf_("SPP ACK da msg %d\n", payload[0]);
    }
}
static void feed_data(id data) {
    const bp_u8 *bytes;
    unsigned long n;
    if (!data || !responds(data, "bytes")) return;
    bytes = (const bp_u8 *)objc_msgSend(data, sel("bytes"));
    n = (unsigned long)objc_msgSend(data, sel("length"));
    if (bytes && n) bp_stream_feed(&g_stream, bytes, (int)n, on_packet, 0);
}

/* ---------- protocolo: envio ---------- */
static int send_msg(bp_u8 msg_id, const bp_u8 *payload, int len) {
    bp_u8 pkt[256];
    int n = bp_build(msg_id, payload, len, pkt, sizeof(pkt));
    id data;
    if (!n) return 0;
    if (!g_channel) {
        logf_("Comando msg %d NAO enviado: sem canal SPP aberto.\n", msg_id);
        if (status_label)
            objc_msgSend(status_label, sel("setText:"),
                str("Sem canal SPP — comando não enviado (veja o log)"));
        save_log();
        return 0;
    }
    data = objc_msgSend(cls("NSData"), sel("dataWithBytes:length:"), pkt,
                        (unsigned long)n);
    if (responds(g_channel, "writeData:")) msg1(g_channel, "writeData:", data);
    else if (responds(g_channel, "sendData:")) msg1(g_channel, "sendData:", data);
    else if (responds(g_channel, "write:")) {
        typedef long (*Fn)(id, SEL, const void *, unsigned long);
        ((Fn)objc_msgSend)(g_channel, sel("write:maxLength:"), pkt, (unsigned long)n);
    } else {
        logf_("Canal sem writeData:/sendData: conhecidos.\n");
        return 0;
    }
    logf_("SPP -> msg %d (%d bytes)\n", msg_id, n);
    save_log();
    return 1;
}

/* ---------- BluetoothManager: diagnostico e tentativa de canal ---------- */
static int contains_ci(const char *h, const char *needle) {
    size_t i, j;
    if (!h || !needle) return 0;
    for (i = 0; h[i]; i++) {
        for (j = 0; needle[j]; j++) {
            char a = h[i + j], b = needle[j];
            if (!a) break;
            if (a >= 'A' && a <= 'Z') a += 32;
            if (b >= 'A' && b <= 'Z') b += 32;
            if (a != b) break;
        }
        if (!needle[j]) return 1;
    }
    return 0;
}
static void dump_all_methods(Class klass, const char *label) {
    unsigned int count = 0, i;
    Method *methods;
    if (!klass) { logf_("\n[%s] classe ausente\n", label); return; }
    methods = class_copyMethodList(klass, &count);
    logf_("\n[%s] %s - %u metodos (TODOS):\n", label, class_getName(klass), count);
    for (i = 0; methods && i < count; i++)
        logf_("  %s\n", sel_getName(method_getName(methods[i])));
    if (methods) free(methods);
}
static id bt_manager(void) {
    void *h = dlopen("/System/Library/PrivateFrameworks/BluetoothManager.framework/BluetoothManager", 1);
    Class mc;
    logf_("BluetoothManager dlopen: %s\n", h ? "OK" : "FALHOU");
    if (!h) logf_("dlerror: %s\n", dlerror() ? dlerror() : "?");
    mc = objc_getClass("BluetoothManager");
    if (mc && responds((id)mc, "sharedInstance"))
        return msg((id)mc, "sharedInstance");
    return 0;
}
static id retain_obj(id o) {
    if (o && responds(o, "retain")) msg(o, "retain");
    return o;
}
static void set_device(id dev) {
    if (g_device == dev) return;
    if (dev) retain_obj(dev);
    if (g_device && responds(g_device, "release")) msg(g_device, "release");
    g_device = dev;
}
/* nome do aparelho por qualquer seletor conhecido */
static const char *device_name(id dev) {
    static const char *sels[] = {"name", "deviceName", "displayName",
                                 "localName", "productName", 0};
    int i;
    for (i = 0; sels[i]; i++) {
        if (responds(dev, sels[i])) {
            const char *n = utf8(msg(dev, sels[i]));
            if (n && n[0] && strcmp(n, "(null)") != 0) return n;
        }
    }
    return "?";
}
static const char *device_addr(id dev) {
    static const char *sels[] = {"address", "deviceAddress", "btAddress", 0};
    int i;
    for (i = 0; sels[i]; i++) {
        if (responds(dev, sels[i])) {
            const char *a = utf8(msg(dev, sels[i]));
            if (a && a[0] && strcmp(a, "(null)") != 0) return a;
        }
    }
    return "?";
}
/* mascara endereco no log exportavel: mantem so o fim */
static const char *mask_addr(const char *a, char *buf, size_t n) {
    size_t len;
    if (!a) a = "?";
    len = strlen(a);
    if (len <= 5) { snprintf(buf, n, "%s", a); return buf; }
    snprintf(buf, n, "**:**:**%s", a + len - 5);
    return buf;
}
static int is_buds_name(const char *name) {
    return contains_ci(name, "buds") || contains_ci(name, "galaxy") ||
           contains_ci(name, "sm-r177") || contains_ci(name, "r177") ||
           contains_ci(name, "samsung");
}
/* Varre TODAS as listas, coleta aparelhos crus (sem duplicar), marca
 * candidatos a Buds e loga resumo fotografavel. Retorna nº de candidatos. */
static int scan_devices(id manager) {
    static const char *lists[] = {"pairedDevices", "pairedBluetoothDevices",
                                  "connectedDevices", "devices", 0};
    int i;
    g_all_count = 0;
    g_candidate_count = 0;
    for (i = 0; lists[i]; i++) {
        id list;
        unsigned long count, j;
        if (!responds(manager, lists[i])) {
            logf_("%s: seletor ausente\n", lists[i]); continue;
        }
        list = msg(manager, lists[i]);
        if (!list || !responds(list, "count")) {
            logf_("%s: (sem lista)\n", lists[i]); continue;
        }
        count = (unsigned long)objc_msgSend(list, sel("count"));
        logf_("%s: %lu aparelho(s)\n", lists[i], count);
        for (j = 0; j < count && j < 30; j++) {
            id dev = objc_msgSend(list, sel("objectAtIndex:"), j);
            const char *name, *addr;
            char masked[64];
            int k, dup = 0;
            if (!dev) continue;
            name = device_name(dev);
            addr = device_addr(dev);
            for (k = 0; k < g_all_count; k++) {
                if (g_all_devices[k] == dev) { dup = 1; break; }
                if (strcmp(addr, "?") != 0 &&
                    strcmp(device_addr(g_all_devices[k]), addr) == 0) {
                    dup = 1; break;
                }
            }
            logf_("  [%s#%lu] %s (%s)%s\n", lists[i], j, name,
                  mask_addr(addr, masked, sizeof(masked)),
                  is_buds_name(name) ? "  <-- candidato Buds" : "");
            if (dup) continue;
            if (g_all_count < 32) {
                g_all_devices[g_all_count++] = retain_obj(dev);
                if (is_buds_name(name) && g_candidate_count < 32)
                    g_candidates[g_candidate_count++] = dev;
            }
        }
    }
    logf_("Resumo: %d aparelho(s) no total, %d candidato(s) a Buds.\n",
          g_all_count, g_candidate_count);
    return g_candidate_count;
}
static id find_buds_device(id manager) {
    scan_devices(manager);
    if (g_candidate_count > 0) {
        g_pick_index = 0;
        set_device(g_candidates[0]);
        return g_device;
    }
    return 0;
}
/* selecao manual: gira entre candidatos (ou todos, se nome for custom) */
static void pick_next_device(void) {
    int pool = g_candidate_count ? g_candidate_count : g_all_count;
    id dev;
    char buf[160], masked[64];
    if (pool == 0) {
        logf_("Trocar fone: nenhum aparelho na lista. Rode Diagnosticar "
              "com Bluetooth ligado e Buds pareado.\n");
        if (status_label) objc_msgSend(status_label, sel("setText:"),
            str("Nenhum aparelho encontrado — pareie nos Ajustes > Bluetooth"));
        save_log(); return;
    }
    g_pick_index = (g_pick_index + 1) % pool;
    dev = g_candidate_count ? g_candidates[g_pick_index]
                            : g_all_devices[g_pick_index];
    set_device(dev);
    snprintf(buf, sizeof(buf), "Fone escolhido %d/%d: %s (%s)",
             g_pick_index + 1, pool, device_name(dev),
             mask_addr(device_addr(dev), masked, sizeof(masked)));
    logf_("%s\n", buf);
    if (status_label)
        objc_msgSend(status_label, sel("setText:"), str(buf));
    save_log();
}
static void run_diagnostic(void) {
    id manager;
    logf_("\n=== LuzBuds v2.0.3 diagnostico ===\n");
    logf_("UUID SPP alvo: %s\n", BP_UUID);
    manager = bt_manager();
    logf_("sharedInstance: %s\n", manager ? "OK" : "null");
    if (manager) {
        static const char *bools[] = {"enabled", "powered", "connectable", 0};
        int i;
        /* resumo primeiro: e o que a foto precisa mostrar */
        for (i = 0; bools[i]; i++)
            logf_("%s: %s\n", bools[i], responds(manager, bools[i])
                  ? ((int)(long)objc_msgSend(manager, sel(bools[i])) ? "1" : "0")
                  : "ausente");
        set_device(0);
        g_pick_index = -1;
        find_buds_device(manager);
        if (g_device) {
            char masked[64];
            logf_("Buds reconhecido: %s (%s)\n", device_name(g_device),
                  mask_addr(device_addr(g_device), masked, sizeof(masked)));
            if (g_candidate_count > 1)
                logf_("Mais de um candidato: use o botao Trocar fone.\n");
            if (status_label) objc_msgSend(status_label, sel("setText:"),
                str("Buds reconhecido — agora toque em 2 · Conectar"));
        } else if (g_all_count > 0) {
            logf_("Nenhum nome de Buds/Galaxy/Samsung na lista acima. "
                  "Se o fone tem nome personalizado, use Trocar fone "
                  "para escolher manualmente.\n");
            if (status_label) objc_msgSend(status_label, sel("setText:"),
                str("Fone não reconhecido pelo nome — use Trocar fone"));
        } else {
            logf_("NENHUM aparelho pareado visivel. Confira: modo aviao "
                  "DESLIGADO, Bluetooth ligado e Buds2 pareado em "
                  "Ajustes > Bluetooth (caixa aberta, fones fora, "
                  "desconectado do celular).\n");
            if (status_label) objc_msgSend(status_label, sel("setText:"),
                str("Nenhum aparelho pareado — veja o log do diagnóstico"));
        }
        if (g_device) {
            static const char *objs[] = {"services", "serviceUUIDs",
                                         "connectedServices", 0};
            for (i = 0; objs[i]; i++)
                logf_("device.%s: %s\n", objs[i], responds(g_device, objs[i])
                      ? describe(msg(g_device, objs[i])) : "ausente");
        }
    }
    {
        void *bt = dlopen("/usr/lib/libBTstack.dylib", 1);
        logf_("BTstack presente (/usr/lib/libBTstack.dylib): %s\n",
              bt ? "sim" : "nao");
    }
    logf_("--- dump completo de seletores (para a proxima iteracao) ---\n");
    dump_all_methods(objc_getClass("BluetoothManager"), "BluetoothManager");
    dump_all_methods(object_getClass((id)objc_getClass("BluetoothManager")),
                     "BluetoothManager classe");
    dump_all_methods(objc_getClass("BluetoothDevice"), "BluetoothDevice");
    logf_("=== fim do diagnostico ===\n");
    save_log();
}
/* Tentativa experimental de abrir o canal SPP. Cada passo e logado e so
 * chama seletores que o objeto realmente declara responder. Se nenhum
 * candidato existir, o resultado honesto e: sem canal (ver log). */
static void try_connect(id self) {
    id manager = bt_manager();
    static const char *candidates[] = {
        "openRFCOMMChannel:", "rfcommChannelForUUID:", "openChannelWithUUID:",
        "connectToService:", "connectWithServiceUUID:", "openService:",
        "channelForServiceUUID:", 0
    };
    int i;
    if (!manager) { logf_("Sem BluetoothManager.\n"); save_log(); return; }
    if (!g_device) g_device = find_buds_device(manager);
    if (!g_device) {
        logf_("Buds nao encontrado entre pareados. Pareie nos Ajustes > Bluetooth, modo aviao desligado, ou escolha com Trocar fone.\n");
        if (status_label) objc_msgSend(status_label, sel("setText:"),
            str("Buds não encontrado — pareie nos Ajustes > Bluetooth"));
        save_log(); return;
    }
    if (responds(g_device, "connect")) {
        logf_("Chamando [device connect] (perfis do sistema/A2DP)...\n");
        msg(g_device, "connect");
    }
    for (i = 0; candidates[i]; i++) {
        if (responds(g_device, candidates[i])) {
            id ch;
            logf_("Tentando candidato %s com UUID SPP...\n", candidates[i]);
            ch = msg1(g_device, candidates[i], str(BP_UUID));
            logf_("  retornou: %s\n", describe(ch));
            if (ch && (responds(ch, "writeData:") || responds(ch, "sendData:"))) {
                g_channel = retain_obj(ch);
                if (responds(ch, "setDelegate:")) msg1(ch, "setDelegate:", self);
                logf_("Canal SPP aberto via %s\n", candidates[i]);
                break;
            }
        }
    }
    if (g_channel) {
        bp_u8 pl[3] = {1, 2, 34}; /* MANAGER_INFO honesto: outro fabricante */
        send_msg(BP_MSG_MANAGER_INFO, pl, 3);
        if (status_label) objc_msgSend(status_label, sel("setText:"),
            str("Canal SPP aberto — aguardando status dos fones"));
    } else {
        logf_("Nenhum seletor de canal RFCOMM conhecido respondeu.\n");
        logf_("Mande o log completo: o dump de seletores decide a v2.1.\n");
        if (status_label) objc_msgSend(status_label, sel("setText:"),
            str("Sem canal SPP por esta rota — mande o log do diagnóstico"));
    }
    write_shared_state();
    save_log();
}

/* ---------- acoes da UI ---------- */
static long tag_of(id sender) {
    return responds(sender, "tag") ? (long)objc_msgSend(sender, sel("tag")) : 0;
}
static void act_diag(id self, SEL c, id sender) {
    (void)c; (void)sender; (void)self; run_diagnostic();
}
static void act_connect(id self, SEL c, id sender) {
    (void)c; (void)sender; try_connect(self);
}
static void act_pick(id self, SEL c, id sender) {
    (void)c; (void)sender; (void)self; pick_next_device();
}
static void act_noise(id self, SEL c, id sender) {
    bp_u8 pl[1]; (void)self; (void)c;
    pl[0] = (bp_u8)tag_of(sender);
    send_msg(BP_MSG_NOISE_CONTROL, pl, 1);
}
static void act_ambient(id self, SEL c, id sender) {
    bp_u8 pl[1]; (void)self; (void)c;
    pl[0] = (bp_u8)tag_of(sender);
    send_msg(BP_MSG_AMBIENT_VOLUME, pl, 1);
}
static void act_eq(id self, SEL c, id sender) {
    bp_u8 pl[1]; (void)self; (void)c;
    pl[0] = (bp_u8)tag_of(sender);
    send_msg(BP_MSG_EQUALIZER, pl, 1);
}
static void act_find(id self, SEL c, id sender) {
    (void)self; (void)c;
    send_msg(tag_of(sender) ? BP_MSG_FIND_STOP : BP_MSG_FIND_START, 0, 0);
}
static void act_touch_lock(id self, SEL c, id sender) {
    /* formato avancado 7 bytes; mestre=1 libera, 0 bloqueia tudo */
    bp_u8 pl[7] = {0, 0, 0, 0, 0, 0, 0};
    (void)self; (void)c;
    pl[0] = tag_of(sender) ? 0 : 1;
    send_msg(BP_MSG_TOUCH_LOCK, pl, 7);
}
static void act_one_earbud(id self, SEL c, id sender) {
    bp_u8 pl[1]; (void)self; (void)c;
    pl[0] = (bp_u8)tag_of(sender);
    send_msg(BP_MSG_NOISE_ONE_EARBUD, pl, 1);
}
static void act_edge(id self, SEL c, id sender) {
    bp_u8 pl[1]; (void)self; (void)c;
    pl[0] = (bp_u8)tag_of(sender);
    send_msg(BP_MSG_EDGE_DOUBLE_TAP, pl, 1);
}
static void act_hold(id self, SEL c, id sender) {
    /* tag = lado*10 + acao; mantem o outro lado como esta (ou noise) */
    long t = tag_of(sender);
    bp_u8 pl[2];
    (void)self; (void)c;
    pl[0] = (bp_u8)(g_has_status && g_status.hold_left > 0 ? g_status.hold_left : BP_HOLD_NOISE);
    pl[1] = (bp_u8)(g_has_status && g_status.hold_right > 0 ? g_status.hold_right : BP_HOLD_NOISE);
    pl[t / 10] = (bp_u8)(t % 10);
    send_msg(BP_MSG_HOLD_ACTION, pl, 2);
}
static void act_alerts(id self, SEL c, id sender) {
    (void)self; (void)c;
    g_alerts_on = tag_of(sender) ? 1 : 0;
    logf_("Alertas de bateria fraca: %s (limiares %d%%/%d%%)\n",
          g_alerts_on ? "ligados" : "desligados", g_thresh_hi, g_thresh_lo);
    if (status_label) objc_msgSend(status_label, sel("setText:"),
        str(g_alerts_on ? "Alertas de bateria fraca ligados"
                        : "Alertas de bateria fraca desligados"));
    save_log();
}
static void act_thresh(id self, SEL c, id sender) {
    (void)self; (void)c;
    g_thresh_hi = (int)tag_of(sender);
    if (g_thresh_lo >= g_thresh_hi) g_thresh_lo = g_thresh_hi / 2;
    g_alerted[0] = g_alerted[1] = g_alerted[2] = 0;
    logf_("Limiar de alerta: %d%% (segundo aviso %d%%)\n",
          g_thresh_hi, g_thresh_lo);
    check_battery_alerts();
    save_log();
}
/* callbacks de dados (assinaturas candidatas; so chamados se o canal existir) */
static void cb_data1(id self, SEL c, id a, id data) {
    (void)self; (void)c; (void)a; feed_data(data);
}
static void cb_data2(id self, SEL c, id data) {
    (void)self; (void)c; feed_data(data);
}

/* ---------- construcao da UI ---------- */
static id make_label(id parent, float x, float y, float w, float h,
                     const char *text, float size, int bold, id col) {
    id l = objc_msgSend(msg(cls("UILabel"), "alloc"), sel("initWithFrame:"),
                        (struct Rect){x, y, w, h});
    objc_msgSend(l, sel("setText:"), str(text));
    objc_msgSend(l, sel("setTextColor:"), col);
    objc_msgSend(l, sel("setBackgroundColor:"), msg(cls("UIColor"), "clearColor"));
    objc_msgSend(l, sel("setNumberOfLines:"), (long)0);
    {
        typedef id (*Fn)(id, SEL, CGFloat);
        id f = ((Fn)objc_msgSend)(cls("UIFont"),
            sel(bold ? "boldSystemFontOfSize:" : "systemFontOfSize:"), size);
        objc_msgSend(l, sel("setFont:"), f);
    }
    msg1(parent, "addSubview:", l);
    return l;
}
static id make_button(id parent, float x, float y, float w, float h,
                      const char *title, id target, const char *action,
                      long tag, int primary) {
    id b = objc_msgSend(cls("UIButton"), sel("buttonWithType:"), (long)0);
    set_frame(b, x, y, w, h);
    objc_msgSend(b, sel("setTitle:forState:"), str(title), (long)0);
    objc_msgSend(b, sel("setTitleColor:forState:"),
                 msg(cls("UIColor"), "whiteColor"), (long)0);
    objc_msgSend(b, sel("setBackgroundColor:"),
                 primary ? color(0.55f, 0.42f, 0.96f) : color(0.22f, 0.19f, 0.38f));
    objc_msgSend(b, sel("setTag:"), tag);
    objc_msgSend(b, sel("addTarget:action:forControlEvents:"),
                 target, sel(action), (long)64);
    corner(b, 12);
    msg1(parent, "addSubview:", b);
    return b;
}
static id make_card(id parent, float y, float h) {
    id v = objc_msgSend(msg(cls("UIView"), "alloc"), sel("initWithFrame:"),
                        (struct Rect){14, y, 292, h});
    objc_msgSend(v, sel("setBackgroundColor:"), color(0.17f, 0.15f, 0.28f));
    corner(v, 16);
    msg1(parent, "addSubview:", v);
    return v;
}

static int did_finish(id self, SEL c, id app, id opts) {
    id window, controller, scroll;
    float y = 16;
    int i;
    (void)c; (void)app; (void)opts;
    boot_log("didFinishLaunching inicio\n");
    dlopen("/System/Library/Frameworks/UIKit.framework/UIKit", 1);
    window = objc_msgSend(msg(cls("UIWindow"), "alloc"), sel("initWithFrame:"),
                          (struct Rect){0, 0, 320, 480});
    controller = msg(msg(cls("UIViewController"), "alloc"), "init");
    root_view = msg(controller, "view");
    objc_msgSend(root_view, sel("setBackgroundColor:"), color(0.09f, 0.08f, 0.16f));
    scroll = objc_msgSend(msg(cls("UIScrollView"), "alloc"), sel("initWithFrame:"),
                          (struct Rect){0, 0, 320, 480});
    msg1(root_view, "addSubview:", scroll);

    make_label(scroll, 16, y, 288, 34, "LuzBuds", 28, 1, msg(cls("UIColor"), "whiteColor"));
    y += 36;
    make_label(scroll, 16, y, 288, 22, "Galaxy Buds2 · branco · SM-R177", 14, 0,
               color(0.70f, 0.67f, 0.80f));
    y += 28;
    {
        id img = msg1(cls("UIImage"), "imageNamed:", str("buds-hero.png"));
        if (img) {
            id iv = objc_msgSend(msg(cls("UIImageView"), "alloc"),
                                 sel("initWithFrame:"), (struct Rect){40, y, 240, 163});
            objc_msgSend(iv, sel("setImage:"), img);
            objc_msgSend(iv, sel("setContentMode:"), (long)1);
            msg1(scroll, "addSubview:", iv);
        }
        y += 170;
    }
    status_label = make_label(scroll, 16, y, 288, 40,
        "Aguardando conexão — sem leitura real ainda", 14, 1,
        color(0.98f, 0.75f, 0.14f));
    y += 44;
    make_button(scroll, 14, y, 142, 46, "1 · Diagnosticar", self, "actDiag:", 0, 0);
    make_button(scroll, 164, y, 142, 46, "2 · Conectar", self, "actConnect:", 0, 1);
    y += 54;
    make_button(scroll, 14, y, 292, 40, "Trocar fone (seleção manual)",
                self, "actPick:", 0, 0);
    y += 52;

    /* bateria */
    {
        id card = make_card(scroll, y, 150);
        make_label(card, 16, 8, 260, 24, "Bateria", 17, 1, msg(cls("UIColor"), "whiteColor"));
        for (i = 0; i < 3; i++) {
            float ry = 38 + i * 38;
            batt_label[i] = make_label(card, 16, ry, 260, 20, "—", 15, 0,
                                       msg(cls("UIColor"), "whiteColor"));
            {
                id track = objc_msgSend(msg(cls("UIView"), "alloc"),
                    sel("initWithFrame:"), (struct Rect){16, ry + 22, 220, 10});
                objc_msgSend(track, sel("setBackgroundColor:"),
                             color(0.12f, 0.10f, 0.22f));
                corner(track, 5);
                msg1(card, "addSubview:", track);
                batt_bar[i] = objc_msgSend(msg(cls("UIView"), "alloc"),
                    sel("initWithFrame:"), (struct Rect){16, 0, 0, 10});
                corner(batt_bar[i], 5);
                msg1(track, "addSubview:", batt_bar[i]);
            }
        }
        y += 162;
    }
    /* ruido */
    {
        id card = make_card(scroll, y, 168);
        make_label(card, 16, 8, 260, 24, "Controle de ruído", 17, 1,
                   msg(cls("UIColor"), "whiteColor"));
        noise_label = make_label(card, 16, 34, 260, 20, "Ruído: —", 14, 0,
                                 color(0.70f, 0.67f, 0.80f));
        make_button(card, 16, 60, 84, 40, "Deslig.", self, "actNoise:", BP_NOISE_OFF, 0);
        make_button(card, 104, 60, 84, 40, "ANC", self, "actNoise:", BP_NOISE_ANC, 1);
        make_button(card, 192, 60, 84, 40, "Ambiente", self, "actNoise:", BP_NOISE_AMBIENT, 0);
        make_label(card, 16, 106, 260, 18, "Som ambiente: nível", 13, 0,
                   color(0.70f, 0.67f, 0.80f));
        make_button(card, 16, 126, 84, 34, "Baixo", self, "actAmbient:", 0, 0);
        make_button(card, 104, 126, 84, 34, "Médio", self, "actAmbient:", 1, 0);
        make_button(card, 192, 126, 84, 34, "Alto", self, "actAmbient:", 2, 0);
        y += 180;
    }
    /* equalizador */
    {
        static const char *eqs[] = {"Normal", "Graves+", "Suave",
                                    "Dinâmico", "Claro", "Agudos+"};
        id card = make_card(scroll, y, 150);
        make_label(card, 16, 8, 260, 24, "Equalizador", 17, 1,
                   msg(cls("UIColor"), "whiteColor"));
        eq_label = make_label(card, 16, 34, 260, 20, "Equalizador: —", 14, 0,
                              color(0.70f, 0.67f, 0.80f));
        for (i = 0; i < 6; i++)
            make_button(card, 16 + (i % 3) * 88, 60 + (i / 3) * 44, 84, 38,
                        eqs[i], self, "actEq:", i, 0);
        y += 162;
    }
    /* ajustes */
    {
        id card = make_card(scroll, y, 330);
        float ry = 40;
        make_label(card, 16, 8, 260, 24, "Ajustes dos fones", 17, 1,
                   msg(cls("UIColor"), "whiteColor"));
        make_label(card, 16, ry, 260, 34,
            "Normalização de volume: o Buds2 não tem esse recurso "
            "(é de modelos mais novos). Nada a ligar aqui.", 12, 0,
            color(0.98f, 0.75f, 0.14f));
        ry += 42;
        make_button(card, 16, ry, 128, 38, "Bloquear toque", self, "actTouchLock:", 1, 0);
        make_button(card, 148, ry, 128, 38, "Liberar toque", self, "actTouchLock:", 0, 0);
        ry += 46;
        make_button(card, 16, ry, 128, 38, "ANC 1 fone: sim", self, "actOne:", 1, 0);
        make_button(card, 148, ry, 128, 38, "ANC 1 fone: não", self, "actOne:", 0, 0);
        ry += 46;
        make_button(card, 16, ry, 128, 38, "Borda 2 toques", self, "actEdge:", 1, 0);
        make_button(card, 148, ry, 128, 38, "Borda: deslig.", self, "actEdge:", 0, 0);
        ry += 50;
        make_label(card, 16, ry, 260, 18, "Toque e segurar (esquerdo / direito)", 13, 0,
                   color(0.70f, 0.67f, 0.80f));
        ry += 22;
        make_button(card, 16, ry, 62, 36, "E: ruído", self, "actHold:", 2, 0);
        make_button(card, 82, ry, 62, 36, "E: vol-", self, "actHold:", 3, 0);
        make_button(card, 148, ry, 62, 36, "D: ruído", self, "actHold:", 12, 0);
        make_button(card, 214, ry, 62, 36, "D: vol+", self, "actHold:", 13, 0);
        ry += 44;
        make_button(card, 16, ry, 128, 40, "Encontrar fones", self, "actFind:", 0, 1);
        make_button(card, 148, ry, 128, 40, "Parar busca", self, "actFind:", 1, 0);
        y += 342;
    }
    /* alertas */
    {
        id card = make_card(scroll, y, 168);
        make_label(card, 16, 8, 260, 24, "Alertas de bateria fraca", 17, 1,
                   msg(cls("UIColor"), "whiteColor"));
        make_label(card, 16, 34, 260, 34,
            "Aviso separado p/ esquerdo, direito e caixa. "
            "Só com leitura real; app precisa estar rodando.", 12, 0,
            color(0.70f, 0.67f, 0.80f));
        make_button(card, 16, 72, 128, 38, "Alertas: ligar", self, "actAlerts:", 1, 1);
        make_button(card, 148, 72, 128, 38, "Alertas: deslig.", self, "actAlerts:", 0, 0);
        make_label(card, 16, 116, 120, 18, "Avisar em:", 13, 0,
                   color(0.70f, 0.67f, 0.80f));
        make_button(card, 96, 112, 56, 36, "15%", self, "actThresh:", 15, 0);
        make_button(card, 156, 112, 56, 36, "20%", self, "actThresh:", 20, 0);
        make_button(card, 216, 112, 56, 36, "25%", self, "actThresh:", 25, 0);
        y += 180;
    }
    /* log */
    make_label(scroll, 16, y, 288, 24, "Log (exportável)", 17, 1,
               msg(cls("UIColor"), "whiteColor"));
    y += 28;
    log_view = objc_msgSend(msg(cls("UITextView"), "alloc"),
                            sel("initWithFrame:"), (struct Rect){14, y, 292, 260});
    objc_msgSend(log_view, sel("setEditable:"), (long)0);
    objc_msgSend(log_view, sel("setTextColor:"), msg(cls("UIColor"), "whiteColor"));
    objc_msgSend(log_view, sel("setBackgroundColor:"), color(0.13f, 0.11f, 0.24f));
    corner(log_view, 12);
    msg1(scroll, "addSubview:", log_view);
    y += 276;
    make_label(scroll, 16, y, 288, 52,
        "LuzBuds v2.0.3 · protocolo aprendido do GalaxyBudsClient "
        "(referência GPL-3.0, código próprio). Arte própria.", 11, 0,
        color(0.55f, 0.52f, 0.70f));
    y += 60;
    {
        struct Size cs = {320, y};
        objc_msgSend(scroll, sel("setContentSize:"), cs);
    }
    objc_msgSend(window, sel("setRootViewController:"), controller);
    msg(window, "makeKeyAndVisible");
    boot_log("janela visivel\n");
    logf_("LuzBuds v2.0.3 iniciado. Sem leitura real, nada e inventado.\n");
    logf_("Ordem do teste: 1 Diagnosticar, 2 Conectar, conferir bateria.\n");
    refresh_ui();
    write_shared_state();
    save_log();
    return 1;
}

int main(int argc, char **argv) {
    Class delegate;
    boot_log("main inicio v2.0.3\n");
    dlopen("/System/Library/Frameworks/UIKit.framework/UIKit", 1);
    boot_log("UIKit dlopen ok\n");
    delegate = objc_allocateClassPair(objc_getClass("NSObject"),
                                      "LuzBudsDelegate", 0);
    class_addMethod(delegate, sel("application:didFinishLaunchingWithOptions:"),
                    (void *)did_finish, "c@:@@");
    class_addMethod(delegate, sel("actDiag:"), (void *)act_diag, "v@:@");
    class_addMethod(delegate, sel("actConnect:"), (void *)act_connect, "v@:@");
    class_addMethod(delegate, sel("actPick:"), (void *)act_pick, "v@:@");
    class_addMethod(delegate, sel("actNoise:"), (void *)act_noise, "v@:@");
    class_addMethod(delegate, sel("actAmbient:"), (void *)act_ambient, "v@:@");
    class_addMethod(delegate, sel("actEq:"), (void *)act_eq, "v@:@");
    class_addMethod(delegate, sel("actFind:"), (void *)act_find, "v@:@");
    class_addMethod(delegate, sel("actTouchLock:"), (void *)act_touch_lock, "v@:@");
    class_addMethod(delegate, sel("actOne:"), (void *)act_one_earbud, "v@:@");
    class_addMethod(delegate, sel("actEdge:"), (void *)act_edge, "v@:@");
    class_addMethod(delegate, sel("actHold:"), (void *)act_hold, "v@:@");
    class_addMethod(delegate, sel("actAlerts:"), (void *)act_alerts, "v@:@");
    class_addMethod(delegate, sel("actThresh:"), (void *)act_thresh, "v@:@");
    class_addMethod(delegate, sel("bluetoothDevice:didReceiveData:"),
                    (void *)cb_data1, "v@:@@");
    class_addMethod(delegate, sel("rfcommChannel:didReceiveData:"),
                    (void *)cb_data1, "v@:@@");
    class_addMethod(delegate, sel("didReceiveData:"), (void *)cb_data2, "v@:@");
    objc_registerClassPair(delegate);
    return UIApplicationMain(argc, argv, (id)0, str("LuzBudsDelegate"));
}
