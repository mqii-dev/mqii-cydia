/* LuzBuds Widget 2.0.3 - Central de Notificacoes do iOS 6 (WeeApp).
 * Plugin puro em /System/Library/WeeAppPlugins, sem MobileSubstrate.
 *
 * SEGURANCA MAXIMA: este codigo roda DENTRO do SpringBoard. Qualquer
 * crash aqui congela touch/botoes e pode virar tela branca/crash loop
 * (incidente real 2026-12-29 com a 2.0.1, cujos simbolos ObjC estavam
 * ligados na biblioteca errada). Regras desta versao:
 *  - construtor minimo: so registra a classe, sem dlopen nem UI;
 *  - nenhuma mensagem para objeto de tipo nao conferido;
 *  - state.plist com teto de tamanho e tipos validados (so NSNumber);
 *  - refresh somente na main thread (callback Darwin faz bounce);
 *  - se qualquer classe faltar, view minima ou NULL, nunca abort.
 * Le /var/mobile/Library/LuzBuds/state.plist gravado pelo app LuzBuds.
 * Sem dado real, mostra "sem leitura"; dado velho e rotulado.
 */
typedef unsigned long size_t;
typedef float CGFloat;
int snprintf(char *, size_t, const char *, ...);
void *dlopen(const char *, int);
void *dlsym(void *, const char *);
long time(long *);
typedef void *id;
typedef void *SEL;
typedef void *Class;
extern id objc_msgSend(id, SEL, ...);
extern Class objc_getClass(const char *);
extern SEL sel_registerName(const char *);
extern Class objc_allocateClassPair(Class, const char *, size_t);
extern void objc_registerClassPair(Class);
extern int class_addMethod(Class, SEL, void *, const char *);

struct Rect { CGFloat x, y, w, h; };
static id cls(const char *n) { return (id)objc_getClass(n); }
static SEL sel(const char *n) { return sel_registerName(n); }
static id msg(id o, const char *n) { return o ? objc_msgSend(o, sel(n)) : 0; }
static id msg1(id o, const char *n, id a) {
    return o ? objc_msgSend(o, sel(n), a) : 0;
}
static int responds(id o, const char *n) {
    if (!o) return 0;
    return (int)(long)objc_msgSend(o, sel("respondsToSelector:"), sel(n));
}
static id str(const char *s) {
    id c = cls("NSString");
    if (!c || !responds(c, "stringWithUTF8String:")) return 0;
    return objc_msgSend(c, sel("stringWithUTF8String:"), s ? s : "");
}
static int is_kind(id o, const char *class_name) {
    id c;
    if (!o || !responds(o, "isKindOfClass:")) return 0;
    c = cls(class_name);
    if (!c) return 0;
    return (int)(long)objc_msgSend(o, sel("isKindOfClass:"), c);
}
static int on_main_thread(void) {
    id t = cls("NSThread");
    if (!t || !responds(t, "isMainThread")) return 1;
    return (int)(long)objc_msgSend(t, sel("isMainThread"));
}
static id color(float r, float g, float b) {
    typedef id (*Fn)(id, SEL, CGFloat, CGFloat, CGFloat, CGFloat);
    id c = cls("UIColor");
    if (!c || !responds(c, "colorWithRed:green:blue:alpha:")) return 0;
    return ((Fn)objc_msgSend)(c, sel("colorWithRed:green:blue:alpha:"),
                              r, g, b, 1.0f);
}

static id g_controller, g_view, g_values[3], g_bars[3], g_footer;
static int g_observing;
static const char *g_names[3] = {"Esq.", "Dir.", "Caixa"};
static const char *g_keys[3] = {"batteryLeft", "batteryRight", "batteryCase"};

static id make_label(id parent, float x, float y, float w, float h,
                     const char *text, float size, int bold, id col) {
    id lc = cls("UILabel"), l;
    if (!parent || !lc) return 0;
    l = objc_msgSend(msg(lc, "alloc"), sel("initWithFrame:"),
                     (struct Rect){x, y, w, h});
    if (!l) return 0;
    if (responds(l, "setText:")) objc_msgSend(l, sel("setText:"), str(text));
    if (col && responds(l, "setTextColor:"))
        objc_msgSend(l, sel("setTextColor:"), col);
    if (responds(l, "setBackgroundColor:"))
        objc_msgSend(l, sel("setBackgroundColor:"),
                     msg(cls("UIColor"), "clearColor"));
    if (responds(l, "setFont:")) {
        typedef id (*Fn)(id, SEL, CGFloat);
        id fc = cls("UIFont");
        const char *fn = bold ? "boldSystemFontOfSize:" : "systemFontOfSize:";
        if (fc && responds(fc, fn))
            objc_msgSend(l, sel("setFont:"),
                         ((Fn)objc_msgSend)(fc, sel(fn), size));
    }
    msg1(parent, "addSubview:", l);
    return l; /* alloc + superview: retido de proposito, nunca liberado */
}

/* Le o estado com teto de tamanho e validacao de tipos. Qualquer
 * desvio retorna NULL e o widget mostra "sem leitura". */
static id read_state(void) {
    id path = str("/var/mobile/Library/LuzBuds/state.plist");
    id fm = msg(cls("NSFileManager"), "defaultManager");
    id attrs, size, dict;
    if (!path || !fm || !responds(fm, "attributesOfItemAtPath:error:"))
        return 0;
    attrs = objc_msgSend(fm, sel("attributesOfItemAtPath:error:"), path,
                         (id)0);
    if (!is_kind(attrs, "NSDictionary")) return 0;
    size = msg1(attrs, "objectForKey:", str("NSFileSize"));
    if (!is_kind(size, "NSNumber") || !responds(size, "longLongValue"))
        return 0;
    if ((long)objc_msgSend(size, sel("longLongValue")) > 65536) return 0;
    if (!responds(cls("NSDictionary"), "dictionaryWithContentsOfFile:"))
        return 0;
    dict = msg1(cls("NSDictionary"), "dictionaryWithContentsOfFile:", path);
    return is_kind(dict, "NSDictionary") ? dict : 0;
}

static int number_value(id dict, const char *key, long *out) {
    id v;
    if (!dict) return 0;
    v = msg1(dict, "objectForKey:", str(key));
    if (!is_kind(v, "NSNumber") || !responds(v, "longLongValue")) return 0;
    *out = (long)objc_msgSend(v, sel("longLongValue"));
    return 1;
}

static void refresh(void) {
    id dict;
    long updated = 0, now;
    int i, any = 0;
    if (!g_view || !on_main_thread()) return;
    now = time(0);
    dict = read_state();
    if (number_value(dict, "updatedAt", &updated)) {
        if (updated < 0 || updated > now + 86400) updated = 0;
    } else updated = 0;
    for (i = 0; i < 3; i++) {
        long pct_long;
        int pct = -1;
        char buf[32];
        if (number_value(dict, g_keys[i], &pct_long) &&
            pct_long >= 0 && pct_long <= 100)
            pct = (int)pct_long;
        if (pct >= 0) {
            any = 1;
            snprintf(buf, sizeof(buf), "%d%%", pct);
        } else snprintf(buf, sizeof(buf), "--");
        if (g_values[i] && responds(g_values[i], "setText:"))
            objc_msgSend(g_values[i], sel("setText:"), str(buf));
        if (g_bars[i]) {
            struct Rect f = {0, 0, pct >= 0 ? 0.8f * pct : 0, 6};
            if (responds(g_bars[i], "setFrame:"))
                objc_msgSend(g_bars[i], sel("setFrame:"), f);
            if (responds(g_bars[i], "setBackgroundColor:"))
                objc_msgSend(g_bars[i], sel("setBackgroundColor:"),
                    pct > 20 ? color(0.29f, 0.87f, 0.50f)
                             : (pct > 10 ? color(0.98f, 0.75f, 0.14f)
                                         : color(0.97f, 0.44f, 0.44f)));
        }
    }
    if (g_footer && responds(g_footer, "setText:")) {
        char buf[128];
        if (!any || !updated)
            snprintf(buf, sizeof(buf),
                     "sem leitura ainda - toque p/ abrir o LuzBuds");
        else if (now - updated < 120)
            snprintf(buf, sizeof(buf),
                     "atualizado agora - toque p/ abrir o LuzBuds");
        else if (now - updated < 3600)
            snprintf(buf, sizeof(buf), "atualizado ha %ld min - toque p/ abrir",
                     (now - updated) / 60);
        else
            snprintf(buf, sizeof(buf),
                     "dado antigo (ha %ld h) - abra o LuzBuds p/ atualizar",
                     (now - updated) / 3600);
        objc_msgSend(g_footer, sel("setText:"), str(buf));
    }
}

static void w_refresh_main(id self, SEL c) {
    (void)self; (void)c;
    refresh();
}
static void darwin_cb(void *center, void *observer, id name, void *object,
                      void *info) {
    (void)center; (void)observer; (void)name; (void)object; (void)info;
    /* Callback pode vir fora da main thread: nunca tocar UIKit aqui. */
    if (g_controller &&
        responds(g_controller, "performSelectorOnMainThread:withObject:waitUntilDone:"))
        objc_msgSend(g_controller,
                     sel("performSelectorOnMainThread:withObject:waitUntilDone:"),
                     sel("luzbudsRefresh"), (id)0, 0);
}
static void observe_darwin(void) {
    void *cf;
    typedef void *(*GetFn)(void);
    typedef void (*AddFn)(void *, void *, void *, id, void *, int);
    GetFn get; AddFn add;
    id name;
    if (g_observing) return;
    cf = dlopen("/System/Library/Frameworks/CoreFoundation.framework/CoreFoundation", 1);
    if (!cf) return;
    get = (GetFn)dlsym(cf, "CFNotificationCenterGetDarwinNotifyCenter");
    add = (AddFn)dlsym(cf, "CFNotificationCenterAddObserver");
    name = str("dev.mqii.luzbuds.stateChanged");
    if (get && add && name) {
        add(get(), (void *)1, (void *)darwin_cb, name, 0, 0);
        g_observing = 1;
    }
}

static id w_view(id self, SEL c) {
    int i;
    id vc;
    (void)c;
    g_controller = self;
    if (g_view) { refresh(); return g_view; }
    vc = cls("UIView");
    if (!vc) return 0;
    g_view = objc_msgSend(msg(vc, "alloc"), sel("initWithFrame:"),
                          (struct Rect){2, 0, 316, 92});
    if (!g_view) return 0;
    if (responds(g_view, "setBackgroundColor:"))
        objc_msgSend(g_view, sel("setBackgroundColor:"),
                     color(0.15f, 0.13f, 0.25f));
    make_label(g_view, 12, 6, 292, 20, "LuzBuds - Galaxy Buds2",
               14, 1, msg(cls("UIColor"), "whiteColor"));
    for (i = 0; i < 3; i++) {
        float x = 12 + i * 102;
        id track;
        make_label(g_view, x, 28, 90, 16, g_names[i], 12, 0,
                   color(0.70f, 0.67f, 0.80f));
        g_values[i] = make_label(g_view, x, 42, 90, 24, "--", 20, 1,
                                 msg(cls("UIColor"), "whiteColor"));
        track = objc_msgSend(msg(vc, "alloc"), sel("initWithFrame:"),
                             (struct Rect){x, 68, 80, 6});
        if (!track) continue;
        if (responds(track, "setBackgroundColor:"))
            objc_msgSend(track, sel("setBackgroundColor:"),
                         color(0.09f, 0.08f, 0.16f));
        msg1(g_view, "addSubview:", track);
        g_bars[i] = objc_msgSend(msg(vc, "alloc"), sel("initWithFrame:"),
                                 (struct Rect){0, 0, 0, 6});
        if (g_bars[i]) msg1(track, "addSubview:", g_bars[i]);
    }
    g_footer = make_label(g_view, 12, 76, 292, 14, "", 10, 0,
                          color(0.70f, 0.67f, 0.80f));
    observe_darwin();
    refresh();
    return g_view;
}
static CGFloat w_height(id self, SEL c) { (void)self; (void)c; return 92.0f; }
static void w_will_appear(id self, SEL c) {
    (void)c;
    g_controller = self;
    refresh();
}
static id w_launch_url(id self, SEL c) {
    (void)self; (void)c;
    if (responds(cls("NSURL"), "URLWithString:"))
        return msg1(cls("NSURL"), "URLWithString:", str("luzbuds://"));
    return 0;
}

/* Construtor MINIMO: so registra a classe controladora. Sem dlopen,
 * sem UI, sem leitura de arquivo - nada que possa derrubar o
 * SpringBoard na carga do bundle. */
__attribute__((constructor))
static void luzbuds_widget_init(void) {
    Class klass, super;
    if (objc_getClass("LuzBudsWidgetController")) return;
    super = objc_getClass("NSObject");
    if (!super) return;
    klass = objc_allocateClassPair(super, "LuzBudsWidgetController", 0);
    if (!klass) return;
    class_addMethod(klass, sel("view"), (void *)w_view, "@@:");
    class_addMethod(klass, sel("viewHeight"), (void *)w_height, "f@:");
    class_addMethod(klass, sel("viewWillAppear"), (void *)w_will_appear, "v@:");
    class_addMethod(klass, sel("viewDidAppear"), (void *)w_will_appear, "v@:");
    class_addMethod(klass, sel("launchURL"), (void *)w_launch_url, "@@:");
    class_addMethod(klass, sel("luzbudsRefresh"), (void *)w_refresh_main, "v@:");
    objc_registerClassPair(klass);
}
