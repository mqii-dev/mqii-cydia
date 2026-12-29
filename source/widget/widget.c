/* LuzBuds Widget - Central de Notificacoes do iOS 6 (WeeApp/BulletinBoard).
 * Plugin puro em /System/Library/WeeAppPlugins, sem MobileSubstrate.
 * Le /var/mobile/Library/LuzBuds/state.plist gravado pelo app LuzBuds e
 * escuta a notificacao Darwin dev.mqii.luzbuds.stateChanged.
 * Sem dado real, mostra "sem leitura"; dado velho e rotulado como antigo.
 * Codigo defensivo: roda dentro do SpringBoard, nao pode crashar.
 */
typedef unsigned long size_t;
typedef __builtin_va_list va_list;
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
static id msg(id o, const char *n) { return objc_msgSend(o, sel(n)); }
static id msg1(id o, const char *n, id a) { return objc_msgSend(o, sel(n), a); }
static id str(const char *s) {
    return objc_msgSend(cls("NSString"), sel("stringWithUTF8String:"), s ? s : "");
}
static int responds(id o, const char *n) {
    if (!o) return 0;
    return (int)(long)objc_msgSend(o, sel("respondsToSelector:"), sel(n));
}
static id color(float r, float g, float b) {
    typedef id (*Fn)(id, SEL, CGFloat, CGFloat, CGFloat, CGFloat);
    return ((Fn)objc_msgSend)(cls("UIColor"), sel("colorWithRed:green:blue:alpha:"),
                              r, g, b, 1.0f);
}

static id g_view, g_title, g_values[3], g_bars[3], g_footer;
static const char *g_names[3] = {"Esq.", "Dir.", "Caixa"};
static const char *g_keys[3] = {"batteryLeft", "batteryRight", "batteryCase"};

static id make_label(id parent, float x, float y, float w, float h,
                     const char *text, float size, int bold, id col) {
    id l = objc_msgSend(msg(cls("UILabel"), "alloc"), sel("initWithFrame:"),
                        (struct Rect){x, y, w, h});
    objc_msgSend(l, sel("setText:"), str(text));
    objc_msgSend(l, sel("setTextColor:"), col);
    objc_msgSend(l, sel("setBackgroundColor:"), msg(cls("UIColor"), "clearColor"));
    {
        typedef id (*Fn)(id, SEL, CGFloat);
        objc_msgSend(l, sel("setFont:"), ((Fn)objc_msgSend)(cls("UIFont"),
            sel(bold ? "boldSystemFontOfSize:" : "systemFontOfSize:"), size));
    }
    msg1(parent, "addSubview:", l);
    return l;
}

static void refresh(void) {
    id dict = 0;
    long updated = 0, now = time(0);
    int i, any = 0;
    if (!g_view) return;
    if (responds(cls("NSDictionary"), "dictionaryWithContentsOfFile:"))
        dict = msg1(cls("NSDictionary"), "dictionaryWithContentsOfFile:",
                    str("/var/mobile/Library/LuzBuds/state.plist"));
    if (dict && responds(dict, "objectForKey:")) {
        id u = msg1(dict, "objectForKey:", str("updatedAt"));
        if (u && responds(u, "longLongValue"))
            updated = (long)objc_msgSend(u, sel("longLongValue"));
    }
    for (i = 0; i < 3; i++) {
        int pct = -1;
        char buf[32];
        if (dict && responds(dict, "objectForKey:")) {
            id v = msg1(dict, "objectForKey:", str(g_keys[i]));
            if (v && responds(v, "intValue"))
                pct = (int)(long)objc_msgSend(v, sel("intValue"));
        }
        if (pct >= 0 && pct <= 100) {
            any = 1;
            snprintf(buf, sizeof(buf), "%d%%", pct);
        } else snprintf(buf, sizeof(buf), "—");
        objc_msgSend(g_values[i], sel("setText:"), str(buf));
        if (g_bars[i]) {
            struct Rect f = {0, 0, pct >= 0 ? 0.8f * pct : 0, 6};
            objc_msgSend(g_bars[i], sel("setFrame:"), f);
            objc_msgSend(g_bars[i], sel("setBackgroundColor:"),
                pct > 20 ? color(0.29f, 0.87f, 0.50f)
                         : (pct > 10 ? color(0.98f, 0.75f, 0.14f)
                                     : color(0.97f, 0.44f, 0.44f)));
        }
    }
    if (g_footer) {
        char buf[128];
        if (!any || !updated)
            snprintf(buf, sizeof(buf), "sem leitura ainda · toque p/ abrir o LuzBuds");
        else if (now - updated < 120)
            snprintf(buf, sizeof(buf), "atualizado agora · toque p/ abrir o LuzBuds");
        else if (now - updated < 3600)
            snprintf(buf, sizeof(buf), "atualizado há %ld min · toque p/ abrir",
                     (now - updated) / 60);
        else
            snprintf(buf, sizeof(buf),
                     "dado antigo (há %ld h) · abra o LuzBuds p/ atualizar",
                     (now - updated) / 3600);
        objc_msgSend(g_footer, sel("setText:"), str(buf));
    }
}

static void darwin_cb(void *center, void *observer, id name, void *object,
                      void *info) {
    (void)center; (void)observer; (void)name; (void)object; (void)info;
    refresh();
}
static void observe_darwin(void) {
    void *cf = dlopen("/System/Library/Frameworks/CoreFoundation.framework/CoreFoundation", 1);
    typedef void *(*GetFn)(void);
    typedef void (*AddFn)(void *, void *, void *, id, void *, int);
    GetFn get; AddFn add;
    if (!cf) return;
    get = (GetFn)dlsym(cf, "CFNotificationCenterGetDarwinNotifyCenter");
    add = (AddFn)dlsym(cf, "CFNotificationCenterAddObserver");
    if (get && add)
        add(get(), (void *)1, (void *)darwin_cb,
            str("dev.mqii.luzbuds.stateChanged"), 0, 0);
}

static id w_view(id self, SEL c) {
    int i;
    (void)self; (void)c;
    if (g_view) { refresh(); return g_view; }
    g_view = objc_msgSend(msg(cls("UIView"), "alloc"), sel("initWithFrame:"),
                          (struct Rect){2, 0, 316, 92});
    objc_msgSend(g_view, sel("setBackgroundColor:"), color(0.15f, 0.13f, 0.25f));
    g_title = make_label(g_view, 12, 6, 292, 20, "LuzBuds · Galaxy Buds2",
                         14, 1, msg(cls("UIColor"), "whiteColor"));
    for (i = 0; i < 3; i++) {
        float x = 12 + i * 102;
        id track;
        make_label(g_view, x, 28, 90, 16, g_names[i], 12, 0,
                   color(0.70f, 0.67f, 0.80f));
        g_values[i] = make_label(g_view, x, 42, 90, 24, "—", 20, 1,
                                 msg(cls("UIColor"), "whiteColor"));
        track = objc_msgSend(msg(cls("UIView"), "alloc"), sel("initWithFrame:"),
                             (struct Rect){x, 68, 80, 6});
        objc_msgSend(track, sel("setBackgroundColor:"), color(0.09f, 0.08f, 0.16f));
        msg1(g_view, "addSubview:", track);
        g_bars[i] = objc_msgSend(msg(cls("UIView"), "alloc"), sel("initWithFrame:"),
                                 (struct Rect){0, 0, 0, 6});
        msg1(track, "addSubview:", g_bars[i]);
    }
    g_footer = make_label(g_view, 12, 76, 292, 14, "", 10, 0,
                          color(0.70f, 0.67f, 0.80f));
    observe_darwin();
    refresh();
    return g_view;
}
static CGFloat w_height(id self, SEL c) { (void)self; (void)c; return 92.0f; }
static void w_will_appear(id self, SEL c) { (void)self; (void)c; refresh(); }
static id w_launch_url(id self, SEL c) {
    (void)self; (void)c;
    if (responds(cls("NSURL"), "URLWithString:"))
        return msg1(cls("NSURL"), "URLWithString:", str("luzbuds://"));
    return 0;
}

/* Registra a classe controladora ao carregar o bundle. */
__attribute__((constructor))
static void luzbuds_widget_init(void) {
    Class klass;
    dlopen("/System/Library/Frameworks/UIKit.framework/UIKit", 1);
    if (objc_getClass("LuzBudsWidgetController")) return;
    klass = objc_allocateClassPair(objc_getClass("NSObject"),
                                   "LuzBudsWidgetController", 0);
    if (!klass) return;
    class_addMethod(klass, sel("view"), (void *)w_view, "@@:");
    class_addMethod(klass, sel("viewHeight"), (void *)w_height, "f@:");
    class_addMethod(klass, sel("viewWillAppear"), (void *)w_will_appear, "v@:");
    class_addMethod(klass, sel("viewDidAppear"), (void *)w_will_appear, "v@:");
    class_addMethod(klass, sel("launchURL"), (void *)w_launch_url, "@@:");
    objc_registerClassPair(klass);
}
