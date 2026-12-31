#!/usr/bin/env python3
"""Gera index.html + assets Bocchi do mqii-cydia. Dados conferidos no Packages ao vivo 2026-12-30."""
import base64, io, os
from PIL import Image

ROOT = os.path.dirname(os.path.abspath(__file__))
BOCCHI = os.path.expanduser("~/workspace/user/files/3894D0C9-E58A-4796-A9F0-3F03DE2374A9-photo-01152AD6-93EE-41F4-8F75-FCB2B710A2AD.jpg")

def b64_png(img, path):
    buf = io.BytesIO(); img.save(buf, "PNG", optimize=True)
    with open(path, "w") as f: f.write(base64.b64encode(buf.getvalue()).decode())

src = Image.open(BOCCHI).convert("RGB")
for size, name in [(64,"CydiaIcon.png.b64"),(128,"CydiaIcon@2x.png.b64"),(192,"CydiaIcon@3x.png.b64"),(64,"favicon.png.b64")]:
    b64_png(src.resize((size,size), Image.LANCZOS), os.path.join(ROOT,name))
b64_png(src.resize((512,512), Image.LANCZOS), os.path.join(ROOT,"icons","bocchi.png.b64"))

PKGS = [
 ("LuzBuds","2.3.3","dev.mqii.luzbuds","luzbuds","iOS 6.1.6","Utilities",
  "Gerenciador do Galaxy Buds2 (SM-R177): bateria, ANC, som ambiente, equalizador e diagnóstico Bluetooth, com topo centralizado estilo One UI.",
  "Bateria/ANC/EQ reais ainda não provados no aparelho; no modo controle via BTstack a música pausa. Sem leitura real, nenhum número é inventado."),
  ("LuzBuds para iPad","1.0.0","dev.mqii.luzbuds.ipad","luzbuds","iOS 8.4.1 · 9.3.5","Utilities",
  "Versão separada do LuzBuds para iPad: gerenciador do Galaxy Buds2 (SM-R177) com layout de tela grande e rotação.",
  "Pacote separado, não instala junto com o LuzBuds de iOS 6. Sem BTstack não há leitura real dos Buds2 (CoreBluetooth não fala SPP) — o app diagnostica e não inventa bateria. Execução no iPad ainda em teste."),
("LuzBuds Widget","2.0.4","dev.mqii.luzbuds.widget","luzbuds-widget","iOS 6.1.6","Addons",
  "Widget da Central de Notificações com a bateria do Galaxy Buds2 (esquerdo, direito e caixa), lendo o estado gravado pelo LuzBuds.",
  "Depende do LuzBuds. Depois de instalar: respring e ativar em Ajustes > Notificações > LuzBuds."),
 ("SixifyPlus","1.1.7","dev.mqii.sixifyplus","sixifyplus","iOS 6.1.6","Tweaks",
  "Companion do Sixify: desativar Spotify Connect, Smart Shuffle local, DJ Luz, PT-BR parcial e log de diagnóstico.",
  "Exige Sixify 0.3.8 e Spotify Premium. Skin nova desligada por padrão (experimental, em Ajustes). Sem código do Sixify."),
  ("SixifyPlus iPad","1.1.7.1","dev.mqii.sixifyplus.ipad","sixifyplus","iOS 8.4.1 · 9.3.5","Tweaks",
  "Versão separada do SixifyPlus para iPad: desativar Spotify Connect, Smart Shuffle local, DJ Luz e PT-BR parcial, layout escalado pra tela grande.",
  "Exige Sixify e Spotify Premium instalados separadamente — nada do Sixify é redistribuído aqui. Skin desligada por padrão (experimental). Execução no iPad ainda em teste."),
("LuzManga","1.0.9","dev.mqii.luzmanga","luzmanga","iOS 6.1.6","Utilities",
  "Leitor de mangá do MangaDex em PT-BR (fallback rotulado), favoritos, progresso e leitura de EPUB/TXT teus.",
  "Light novel não é baixada: o app lê os teus arquivos. Capítulos PT-BR dependem do MangaDex."),
 ("LuzManga para iPad","1.0.1","dev.mqii.luzmanga.ipad","luzmanga","iOS 8.4.1 · 9.3.5","Utilities",
  "Mesma interface do LuzManga, adaptada ao iPad com rotação e transições suaves. MangaDex PT-BR + EPUB/TXT.",
  "Pacote separado: não instala junto com o LuzManga de iOS 6. Execução no aparelho ainda em teste."),
 ("LuzCord","1.4.0","dev.mqii.luzcord","luzcord","iOS 6.1.6","Utilities",
  "Cliente de Discord leve e não-oficial, feito pros 256 MB do iPod touch 4: login por e-mail e senha (com 2FA) e conversa profissional — bolhas com horário, não lidas/menções, digitando, reações, busca e DMs recentes. Na 1.4.0 as ações viraram ícones (telefone, perfil, responder, reagir, fixar, enviar aviãozinho), sem pilha de botões de texto.",
  "Senha nunca guardada; só o token fica no aparelho, nunca enviado pra mqii. Se o Discord pedir captcha, cai pro login por token. Cliente de terceiros pode violar os termos do Discord — conta secundária recomendada. Abertura da 1.4.0 no emulador ainda não provada (fila); teste no aparelho é o próximo passo."),
  ("LuzCord para iPad","1.4.0","dev.mqii.luzcord.ipad","luzcord","iOS 8.4.1 · 9.3.5","Utilities",
  "Versão separada do LuzCord para iPad: cliente de Discord leve e não-oficial com conversa profissional e ações em ícones (1.4.0), layout de tela grande e rotação.",
  "Pacote separado. Senha nunca guardada; captcha cai pro login por token. Cliente de terceiros pode violar os termos do Discord — conta secundária recomendada. Execução no iPad ainda em teste."),
("Correio skeuo","1.0.0","dev.mqii.correioskeuo","correioskeuo","iOS 6.1.6","Utilities",
  "Cliente de e-mail (Gmail) com a aparência skeuomórfica fiel ao iOS 6 e arte própria, sem marca do Gmail: caixas, entrada, leitura, responder, arquivar, excluir, busca e envio, com TLS moderno embutido.",
  "Login fácil guiado com senha de app do Google digitada só no aparelho — exige verificação em duas etapas (2SV) ligada na conta. Sem push: atualização manual. Anexo ainda só aparece como clipe, sem baixar/abrir."),
  ("Correio skeuo para iPad","1.0.0","dev.mqii.correioskeuo.ipad","correioskeuo","iOS 8.4.1 · 9.3.5","Utilities",
  "Versão separada do Correio skeuo para iPad: e-mail (Gmail) skeuomórfico com layout de tela grande, TLS moderno embutido.",
  "Login com senha de app do Google exige 2SV ligado na conta. Sem push; anexo só como clipe. Execução no iPad ainda em teste."),
("Muse","0.3.2","dev.mqii.muse","claude","iOS 6.1.6","Utilities",
  "Chat do Muse no visual skeuomórfico do Mensagens do iOS 6: tu escreve no iPod e o Muse responde na conversa, pela rota Muse Mail — sem Google e sem 2SV.",
  "Precisa de uma conta de e-mail tua (preset Mailo padrão, GMX alternativo; senha comum digitada só no aparelho) com o endereço verificado no Muse Mail. Resposta em minutos, não instantânea. Login real só o teu iPod prova."),
  ("Muse para iPad","0.3.0","dev.mqii.muse.ipad","claude","iOS 8.4.1 · 9.3.5","Utilities",
  "Versão separada do app Muse para iPad: chat skeuomórfico pela rota Muse Mail, sem Google e sem 2SV, layout de tela grande.",
  "Precisa de conta de e-mail tua (preset GMX, POP3/IMAP ligado) com endereço verificado no Muse Mail. Resposta em minutos. Execução no iPad ainda em teste."),
("LuzTube","1.0.4","dev.mqii.luztube","luztube","iOS 6.1.6","Utilities",
  "Cliente de YouTube leve e não-oficial: início, busca, inscritos, player 360p, comentários, mini-player e continuar assistindo.",
  "Login por código de dispositivo (senha nunca digitada no iPod). Vídeos só adaptativos ou com restrição podem não tocar."),
  ("LuzTube para iPad","1.0.4","dev.mqii.luztube.ipad","luztube","iOS 8.4.1 · 9.3.5","Utilities",
  "Versão separada do LuzTube para iPad: cliente de YouTube leve e não-oficial com layout de tela grande e rotação.",
  "Login/playback ainda não provados no iPad. Vídeos só adaptativos ou com restrição podem não tocar."),
("LuzWeb","1.0.2","dev.mqii.luzweb","luzweb","iOS 6.1.6","Utilities",
  "Navegador virtual remoto: o Chromium moderno roda num servidor em casa e o iPod mostra os frames e manda os toques.",
  "Exige o servidor LuzWeb no mesmo Wi-Fi, sem TLS: só rede de casa, nada de senha de banco."),
  ("LuzWeb para iPad","1.0.2","dev.mqii.luzweb.ipad","luzweb","iOS 8.4.1 · 9.3.5","Utilities",
  "Versão separada do LuzWeb para iPad: navegador virtual remoto com layout de tela grande, Chromium moderno rodando no servidor em casa.",
  "Exige o servidor LuzWeb no mesmo Wi-Fi, sem TLS: só rede de casa. Pareamento/toque ainda não provados no iPad."),
("LuzBoard","1.0","dev.mqii.luzboard","luzboard","iOS 6.1.6","Tweaks",
  "Temas completos estilo DreamBoard: OneUI 7, AOSP e iOS 18 mudando a tela inicial inteira, com gaveta de apps e busca.",
  "⚠️ O mais perigoso da suite: já crashou um iPod ao abrir. Instala por tua conta e risco, por último."),
 ("LuzBoard iPad","0.1.0","dev.mqii.luzboard.ipad","luzboard","iOS 8.4.1 · 9.3.5","Tweaks",
  "Etapa 1 segura do LuzBoard para iPad: diagnóstico INERTE, sem tema — só registra no log a versão do iOS, a tela e o que existe na SpringBoard.",
  "Não cria janela, não aplica tema e não faz hook, mesmo ligado. Kill-switch e resgate no Safe Mode. O tema segue parked; execução no iPad ainda em teste."),
 ("Faxina","1.0.0","dev.mqii.faxina","faxina","iOS 6.1.6 · 8.4.1 · 9.3.5","Utilities",
  "Debloat conservador e reversível com visual skeuo do iOS 6: libera espaço e desativa o que come RAM, item a item, com tamanho medido no aparelho.",
  "Selos SEGURO / CUIDADO / NÃO SEGURO (bloqueado, sem botão). Sem \u201climpar tudo\u201d: confirmação item a item, tudo pra lixeira própria com restaurar. Abertura no emulador ainda não provada (fila); teste no aparelho é o próximo passo."),
]

def data_uri(icon):
    raw=open(os.path.join(ROOT,"icons",icon+".png.b64")).read()
    return "data:image/png;base64,"+"".join(raw.split())

cards = ""
for name, ver, pid, icon, ios, section, desc, warn in PKGS:
    device = "iPod/iPhone/iPad · 256+512 MB" if pid=="dev.mqii.faxina" else ("iPad mini 1 · 512 MB" if "8.4.1" in ios else "iPod touch 4 · 256 MB")
    cards += f"""
      <article class="card" data-busca="{name.lower()} {pid} {ios.lower()} {device.lower()} {desc.lower()}">
        <div class="card-top">
          <img class="icon" src="{data_uri(icon)}" alt="Ícone do {name}" width="64" height="64" loading="lazy">
          <div>
            <h3>{name}</h3>
            <p class="meta"><span class="badge">{ios}</span> <span class="badge ghost">{device}</span> <span class="badge ghost">{section}</span> <span class="ver">v{ver}</span></p>
          </div>
        </div>
        <p class="desc">{desc}</p>
        <p class="warn">{warn}</p>
        <p class="pid"><code>{pid}</code></p>
        <div class="actions">
          <a class="btn" href="depictions/{pid}.html">Detalhes</a>
          <a class="btn ghost" href="pool/{pid}_{ver}_iphoneos-arm.deb">Baixar .deb</a>
        </div>
      </article>"""

html = f"""<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="utf-8">
<meta name="color-scheme" content="light">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>mqii-cydia — apps e tweaks para iOS antigo</title>
<meta name="description" content="Repositório Cydia da mqii: LuzBuds, SixifyPlus, LuzManga, LuzCord, LuzTube, LuzWeb, LuzBoard e mais, para iOS 6.1.6, 8.4.1 e 9.3.5 — iPod touch 4 (256 MB) e iPad mini 1 (512 MB). Feito por mqii e Muse AI.">
<link rel="icon" href="{data_uri('bocchi')}">
<style>
:root{{color-scheme:light;--bg:#faf7fc;--bg2:#f3edf8;--card:#fff;--line:#e6dcf0;--text:#241a33;--muted:#6b5d82;--pink:#d14d82;--pink2:#b83a6e;--accent:#0b6fa4}}
*{{box-sizing:border-box}}button,input{{font:inherit}}body{{margin:0;font-family:-apple-system,'Segoe UI',Roboto,Helvetica,Arial,sans-serif;background:linear-gradient(180deg,var(--bg2),var(--bg) 420px);color:var(--text);line-height:1.55}}
.wrap{{max-width:1080px;margin:0 auto;padding:0 20px 64px}}
header{{text-align:center;padding:56px 0 8px}}
.avatar{{width:132px;height:132px;border-radius:32px;object-fit:cover;border:3px solid var(--pink);box-shadow:0 18px 44px rgba(229,107,154,.35)}}
h1{{font-size:clamp(2.2rem,6vw,3.4rem);margin:18px 0 4px;letter-spacing:-.02em}}
h1 .pink{{color:var(--pink)}}
.tagline{{color:var(--muted);font-size:1.08rem;max-width:640px;margin:0 auto}}
.source{{margin:30px auto 0;max-width:640px;background:var(--card);border:1px solid var(--line);border-radius:16px;padding:18px 20px;text-align:left}}
.source h2{{font-size:.82rem;text-transform:uppercase;letter-spacing:.12em;color:var(--pink);margin:0 0 8px}}
.source p{{margin:0 0 12px;color:var(--muted);font-size:.95rem}}
.copyrow{{display:flex;gap:10px;flex-wrap:wrap}}
code.url{{flex:1;min-width:240px;background:var(--bg);border:1px solid var(--line);border-radius:10px;padding:11px 14px;font-size:.95rem;overflow-x:auto;white-space:nowrap}}
button.copy{{background:var(--pink2);color:#fff;border:0;border-radius:10px;padding:11px 18px;font-weight:600;cursor:pointer}}
button.copy:hover{{filter:brightness(1.1)}}
.stats{{display:flex;gap:12px;justify-content:center;flex-wrap:wrap;margin:26px 0 0}}
.stat{{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:10px 18px;text-align:center}}
.stat b{{display:block;font-size:1.3rem;color:var(--pink)}}.stat span{{color:var(--muted);font-size:.82rem}}
.support{{margin:34px auto 0;max-width:760px;background:var(--card);border:1px solid var(--line);border-radius:16px;padding:20px 22px;text-align:left}}
.support h2{{font-size:.82rem;text-transform:uppercase;letter-spacing:.12em;color:var(--pink);margin:0 0 10px}}
.support p{{margin:0 0 8px;color:var(--muted)}}.support b{{color:var(--text)}}
.search{{margin:40px 0 6px}}
.search input{{width:100%;padding:14px 18px;border-radius:14px;border:1px solid var(--line);background:var(--card);color:var(--text);font-size:1rem}}
.search input:focus{{outline:2px solid var(--pink);outline-offset:2px}}
h2.section{{margin:34px 0 4px;font-size:1.5rem}}
.sub{{color:var(--muted);margin:0 0 18px}}
.grid{{display:grid;grid-template-columns:repeat(auto-fill,minmax(310px,1fr));gap:18px}}
.card{{background:var(--card);border:1px solid var(--line);border-radius:18px;padding:20px;display:flex;flex-direction:column;transition:transform .15s,border-color .15s}}
.card:hover{{transform:translateY(-3px);border-color:var(--pink)}}
.card-top{{display:flex;gap:14px;align-items:center}}
.icon{{border-radius:15px;background:var(--bg2)}}
.card h3{{margin:0;font-size:1.18rem}}
.meta{{margin:4px 0 0;display:flex;gap:6px;align-items:center;flex-wrap:wrap}}
.badge{{background:var(--pink2);color:#fff;border-radius:999px;padding:2px 10px;font-size:.74rem;font-weight:700}}
.badge.ghost{{background:transparent;border:1px solid var(--line);color:var(--muted)}}
.ver{{color:var(--muted);font-size:.85rem}}
.desc{{margin:14px 0 8px}}
.warn{{margin:0;color:var(--muted);font-size:.9rem}}
.pid{{margin:12px 0 0}}.pid code{{color:var(--accent);font-size:.82rem}}
.actions{{margin-top:auto;padding-top:16px;display:flex;gap:10px}}
.btn{{flex:1;text-align:center;background:var(--pink2);color:#fff;text-decoration:none;font-weight:600;border-radius:11px;padding:10px 12px}}
.btn.ghost{{background:transparent;border:1px solid var(--line);color:var(--text)}}
.btn:hover{{filter:brightness(1.12)}}
.empty{{display:none;text-align:center;color:var(--muted);padding:36px 0}}
.note{{margin-top:40px;background:var(--card);border:1px solid var(--line);border-radius:16px;padding:20px 22px;color:var(--muted)}}
.note b{{color:var(--text)}}
footer{{text-align:center;color:var(--muted);margin-top:44px;font-size:.92rem}}
footer a{{color:var(--pink)}}
</style>
</head>
<body>
<div class="wrap">
  <header>
    <img class="avatar" src="{data_uri('bocchi')}" alt="Foto do repo mqii-cydia" width="132" height="132">
    <h1>mqii<span class="pink">-cydia</span></h1>
    <p class="tagline">Apps e tweaks nossos para iOS antigo, englobando os aparelhos do Luiz: <b>iPod touch 4</b> (iOS 6.1.6, 256 MB) e <b>iPad mini 1</b> (iOS 8.4.1 e 9.3.5, 512 MB). Arte própria, limites honestos, feitos por mqii e Muse AI.</p>
    <div class="source">
      <h2>Adicionar no Cydia</h2>
      <p>Fontes → Editar → Adicionar, e cola o endereço:</p>
      <div class="copyrow">
        <code class="url" id="url">https://mqii-dev.github.io/mqii-cydia/</code>
        <button class="copy" id="copiar" type="button">Copiar</button>
      </div>
    </div>
    <div class="stats">
      <div class="stat"><b>{len(PKGS)}</b><span>pacotes</span></div>
      <div class="stat"><b>6.1.6 · 8.4.1 · 9.3.5</b><span>versões de iOS suportadas</span></div>
      <div class="stat"><b>256 + 512 MB</b><span>iPod touch 4 e iPad mini 1</span></div>
    </div>
  </header>

  <section class="support" aria-label="Aparelhos e versões suportados">
    <h2>Suporte</h2>
    <p><b>iPod touch 4</b> — iOS <b>6.1.6</b>, 256 MB de RAM: a maioria dos pacotes, feitos leves pra ele.</p>
    <p><b>iPad mini 1</b> — iOS <b>8.4.1</b> e <b>9.3.5</b>, 512 MB de RAM: versões de iPad, como o LuzManga para iPad.</p>
    <p>O repo no conjunto cobre as três versões; cada pacote traz o selo da versão e do aparelho onde ele roda — nem todo pacote roda em tudo, e o selo diz a verdade de cada um.</p>
  </section>

  <div class="search"><input id="busca" type="search" placeholder="Buscar pacote… (ex.: mangá, buds, discord)" aria-label="Buscar pacote"></div>

  <h2 class="section">Pacotes</h2>
  <p class="sub">Tudo que está no repo agora, com a versão atual de cada um.</p>
  <div class="grid" id="grid">{cards}
  </div>
  <p class="empty" id="vazio">Nenhum pacote com esse nome. Tenta outra busca.</p>

  <div class="note">
    <b>Honestidade primeiro:</b> cada pacote diz o que já foi provado e o que ainda não foi — no emulador, no portão de teste duplo e no aparelho de verdade, nessa ordem. Cliente não-oficial pode parar se o serviço mudar a API, e token/senha ficam sempre só no teu aparelho.
  </div>

  <footer>
    <p>Feito por <b>mqii e Muse AI</b> · <a href="https://github.com/mqii-dev/mqii-cydia">código no GitHub</a> · <a href="https://github.com/mqii-dev/LuzOS">LuzOS</a> · <a href="depictions/chave.html">chave de assinatura</a></p>
  </footer>
</div>
<script>
var busca=document.getElementById('busca'),cards=document.querySelectorAll('.card'),vazio=document.getElementById('vazio');
busca.addEventListener('input',function(){{var q=busca.value.toLowerCase().trim(),n=0;
cards.forEach(function(c){{var ok=!q||c.dataset.busca.indexOf(q)>-1;c.style.display=ok?'':'none';if(ok)n++;}});
vazio.style.display=n?'none':'block';}});
document.getElementById('copiar').addEventListener('click',function(){{var b=this;
function feito(){{b.textContent='Copiado!';setTimeout(function(){{b.textContent='Copiar';}},1800);}}
if(navigator.clipboard&&navigator.clipboard.writeText){{navigator.clipboard.writeText('https://mqii-dev.github.io/mqii-cydia/').then(feito,feito);}}
else{{var r=document.createRange();r.selectNode(document.getElementById('url'));var s=getSelection();s.removeAllRanges();s.addRange(r);try{{document.execCommand('copy');}}catch(e){{}}feito();}}}});
</script>
</body>
</html>
"""
with open(os.path.join(ROOT,"index.html"),"w") as f: f.write(html)
print("index.html", len(html), "bytes;", len(PKGS), "pacotes; assets Bocchi gerados")