#!/usr/bin/env python3
"""Insere card de prints nas depictions (data URI, workflow nao copia imagens).
Screenshot real do emulador quando existe; previa renderizada rotulada quando nao."""
import base64, io, os, re
from PIL import Image
W = os.path.expanduser("~/workspace")
DEP = os.path.join(W, "mqii-cydia-site-v2/depictions")
G = "goals"
# base -> [(caminho, legenda)]  legenda diz real ou previa
REAL = "Print real do emulador iPod touch 4 (iOS 6.1.6)"
PREV = "Prévia renderizada da interface (não é screenshot)"
MAP = {
 "luzbuds": [(f"{G}/gerenciador-galaxy-buds-no-ipod-touch-4/files/previews-v2.3.1/01-topo-centralizado.png", PREV)],
 "luzbuds.widget": [(f"{G}/gerenciador-galaxy-buds-no-ipod-touch-4/files/previews-v2/06-widget-central-notificacoes.png", PREV)],
 "sixifyplus": [(f"{G}/gerenciador-galaxy-buds-no-ipod-touch-4/files/previews-sixifyplus/01-ajustes-sixifyplus.png", PREV),
                (f"{G}/gerenciador-galaxy-buds-no-ipod-touch-4/files/previews-sixifyplus/03-dj-luz.png", PREV)],
 "luzmanga": [(f"{G}/leitor-de-mang-luzmanga-no-ipod-touch-4/files/previews-v1.0.7/01-leitor-simples-320x480.png", PREV),
              ("luzmanga-ipad/previews/01-inicio-768x1024.png", PREV+" — tela de início (versão iPad)")],
 "luzcord": [("luzcord-pro/previews-icons/01-conversa-icones-320x480.png", PREV),
             ("luzcord-pro/previews-icons/02-perfil-icones-320x480.png", PREV),
             ("luzcord-pro/shots/emu-01-login-1.3.0.png", REAL+" — tela de login")],
 "correioskeuo": [("qemu-ipod/shots/correio-pub-open.png", REAL),
                  ("ios6-vivo/gmail-skeuo/previews-correio/correio-leitura.png", PREV)],
 "muse": [("muse-ios6/emu-shots/muse032-safe.png", REAL),
            ("muse-ios6/previews/01-conversa-320x480.png", PREV)],
 "luztube": [(f"{G}/cliente-youtube-luztube-para-ipod-touch-4/files/previews-v1.0.3/02-inicio-320x480.png", PREV),
             (f"{G}/cliente-youtube-luztube-para-ipod-touch-4/files/previews-v1.0.3/01-busca-320x480.png", PREV)],
 "luzweb": [(f"{G}/navegador-luzweb-para-p-ginas-atuais-no-ipod-touch-4/files/previews-remoto/02-navegando-320x480.png", PREV),
            (f"{G}/navegador-luzweb-para-p-ginas-atuais-no-ipod-touch-4/files/previews-remoto/01-pareamento-320x480.png", PREV)],
 "luzboard": [(f"{G}/luzboard-temas-completos-para-springboard-ios-6/files/previews-v1/01-oneui7-inicio-320x480.png", PREV),
              (f"{G}/luzboard-temas-completos-para-springboard-ios-6/files/previews-v1/03-aosp-inicio-320x480.png", PREV),
              (f"{G}/luzboard-temas-completos-para-springboard-ios-6/files/previews-v1/05-ios18-inicio-320x480.png", PREV)],
 "faxina": [("faxina-debloat/previews/1-lista-seguro.png", PREV),
            ("faxina-debloat/previews/2-cuidado-bloqueado.png", PREV),
            ("faxina-debloat/previews/4-lixeira.png", PREV)],
 "fotosskeuo": [("ios6-vivo/fotos-skeuo/emu/fotos101-albuns.png", REAL),
            ("ios6-vivo/fotos-skeuo/emu/fotos101-grade.png", REAL),
            ("ios6-vivo/fotos-skeuo/emu/fotos101-backup.png", REAL)],
 "driveskeuo": [("ios6-vivo/drive-skeuo/emu-lista.png", REAL),
            ("ios6-vivo/drive-skeuo/emu-detalhe.png", REAL),
            ("ios6-vivo/drive-skeuo/emu-conta.png", REAL)],
 "correionativo6": [("ios6-vivo/mail-nativo/emu-shots/mail6-status2.png", REAL+" — app guia"),
            ("ios6-vivo/mail-nativo/previews/guia-inicio.png", PREV)],
 "luzcrunch": [("luzcrunch/emu-shots/luzcrunch-assistir.png", REAL),
            ("luzcrunch/previews/01-assistir-320x480.png", PREV),
            ("luzcrunch/previews/02-episodio-player-320x480.png", PREV)],
 "luzbackup": [("luzbackup/emu-shots/luzbackup-apos-backup4.png", REAL),
            ("luzbackup/previews/1-principal.png", PREV)],
}

IPAD = {
 "luzbuds": [("luz-ipad-ports/luzbuds/previews/01-inicio-768x1024.png", PREV+" — iPad")],
 "luzcord": [("luz-ipad-ports/luzcord/previews/01-conversa-icones-768x1024.png", PREV+" — iPad")],
 "correioskeuo": [("luz-ipad-ports/correio/previews/01-caixa-de-entrada-768x1024.png", PREV+" — iPad"),
                  ("luz-ipad-ports/correio/previews/02-leitura-768x1024.png", PREV+" — iPad")],
 "muse": [("luz-ipad-ports/muse/previews/01-conversa-768x1024.png", PREV+" — iPad")],
 "luztube": [("luz-ipad-ports/luztube/previews/01-inicio-768x1024.png", PREV+" — iPad"),
             ("luz-ipad-ports/luztube/previews/02-video-768x1024.png", PREV+" — iPad")],
 "luzweb": [("luz-ipad-ports/luzweb/previews/02-navegador-768x1024.png", PREV+" — iPad")],
 "luzmanga": [("luzmanga-ipad/previews/01-inicio-768x1024.png", PREV+" — iPad"),
              ("luzmanga-ipad/previews/02-leitor-768x1024.png", PREV+" — iPad")],
}
CSS = (".shots{display:flex;gap:14px;flex-wrap:wrap;justify-content:center}"
".shot{margin:0;text-align:center;max-width:240px}"
".shot img{width:100%;height:auto;border-radius:14px;border:1px solid #e6dcf0;border:1px solid var(--line);box-shadow:0 8px 22px rgba(36,26,51,.14)}"
".shot figcaption{color:#6b5d82;color:var(--muted);font-size:.8rem;margin-top:6px}")

def uri(path):
    im = Image.open(os.path.join(W, path)).convert("RGB")
    if im.width > 480: im = im.resize((480, round(im.height*480/im.width)))
    buf = io.BytesIO(); im.save(buf, "JPEG", quality=72)
    return "data:image/jpeg;base64," + base64.b64encode(buf.getvalue()).decode()

def base_of(pid):
    b = pid.replace("dev.mqii.", "")
    if b == "prototipo.drive.ios6": b = "driveskeuo"
    for suf in (".universal89", ".ios10", ".ios7", ".ios5", ".ipad"):
        if b.endswith(suf): return b[:-len(suf)], suf
    return b, ""

done = 0
for fn in sorted(os.listdir(DEP)):
    if not fn.endswith(".html") or fn == "chave.html": continue
    pid = fn[:-5]; base, suf = base_of(pid)
    if pid == "dev.mqii.luzmanga.universal89":
        items = [("luzmanga-universal89/previews/01-inicio-iphone4s-640x960.png", PREV+" — iPhone 4s"),
                 ("luzmanga-universal89/previews/05-inicio-ipad-768x1024.png", PREV+" — iPad")]
    elif suf == ".ipad" and base in IPAD:
        items = IPAD[base]
    else:
        items = MAP.get(base)
    if not items: print("SEM PRINT", pid); continue
    figs = "".join(f'<figure class="shot"><img src="{uri(p)}" alt="Print do app"><figcaption>{c}</figcaption></figure>'
                   for p, c in items if os.path.exists(os.path.join(W, p)))
    card = f'<div class="card"><h2>Prints</h2><div class="shots">{figs}</div></div>\n'
    path = os.path.join(DEP, fn); html = open(path).read()
    html = re.sub(r'<div class="card"><h2>Prints</h2>.*?</div>\n', '', html, flags=re.S)  # idempotente
    if ".shots{" not in html: html = html.replace("</style>", CSS + "\n</style>")
    anchor = '<div class="card warn">'
    html = html.replace(anchor, card + anchor, 1) if anchor in html else html.replace("<footer>", card + "<footer>", 1)
    open(path, "w").write(html); done += 1
    print(pid, len(items), len(html)//1024, "KB")
print("ok", done)
