# mqii-cydia

<p align="center"><img src="https://mqii-dev.github.io/mqii-cydia/icons/bocchi.png" width="128" alt="Foto do repo mqii-cydia"></p>

Repositório Cydia da **mqii** para iOS antigo, englobando os aparelhos
do Luiz: **iPod touch 4** (iOS 6.1.6, 256 MB de RAM) e **iPad mini 1**
(iOS 8.4.1 e 9.3.5, 512 MB de RAM). Apps e tweaks nossos, com arte
própria, feitos por mqii e Muse AI.

## Suporte

O repo no conjunto cobre **iOS 6.1.6, 8.4.1 e 9.3.5**. Nem todo pacote
roda em tudo: a maioria é para iOS 6.1.6 no iPod touch 4 (256 MB), e as
versões de iPad — como o LuzManga para iPad — são para iOS 8.4.1/9.3.5
no iPad mini 1 (512 MB). Cada pacote traz o selo da versão e do aparelho
onde ele roda, no site e na página de detalhes.
Site do repo: https://mqii-dev.github.io/mqii-cydia/

## Adicionar no Cydia

Fontes → Editar → Adicionar:

```
https://mqii-dev.github.io/mqii-cydia/
```

## Pacotes

| Ícone | Pacote | O que faz / limites honestos | Links |
|---|---|---|---|
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/luzbuds.svg" width="48" alt="LuzBuds"> | **LuzBuds** 2.3.3<br>`dev.mqii.luzbuds` | Gerenciador do Galaxy Buds2 (SM-R177): bateria esquerdo/direito/caixa, ANC, som ambiente, equalizador, alertas e diagnóstico Bluetooth.<br>⚠️ Bateria/ANC/EQ reais ainda não provados no aparelho; no modo controle via BTstack a música pausa. Sem leitura real, nada é inventado. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.luzbuds.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.luzbuds_2.3.3_iphoneos-arm.deb) |
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/luzbuds-widget.svg" width="48" alt="LuzBuds Widget"> | **LuzBuds Widget** 2.0.4<br>`dev.mqii.luzbuds.widget` | Widget da Central de Notificações do iOS 6 com a bateria do Galaxy Buds2 (esquerdo, direito e caixa), lendo o estado gravado pelo LuzBuds.<br>⚠️ Depende do LuzBuds e do estado que ele conseguir gravar; ative em Ajustes > Notificações > LuzBuds após respring. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.luzbuds.widget.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.luzbuds.widget_2.0.4_iphoneos-arm.deb) |
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/sixifyplus.svg" width="48" alt="SixifyPlus"> | **SixifyPlus** 1.1.7<br>`dev.mqii.sixifyplus` | Tweak companion do Sixify: desativar Spotify Connect, Smart Shuffle local, DJ Luz, PT-BR parcial e log de diagnóstico. Interface nova/skin desligada por padrão (experimental, só ligando em Ajustes).<br>⚠️ Exige Sixify 0.3.8 instalado e Spotify Premium. Capas, playlists e play só provam com a conta dela no iPod. Não contém código nem binário do Sixify. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.sixifyplus.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.sixifyplus_1.1.7_iphoneos-arm.deb) |
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/luzmanga.svg" width="48" alt="LuzManga"> | **LuzManga** 1.0.9<br>`dev.mqii.luzmanga` | Leitor de mangá com busca e populares do MangaDex, capítulos em PT-BR (fallback rotulado), favoritos/progresso, e leitura de EPUB/TXT teus (light novel não é baixada).<br>⚠️ Capítulos PT-BR dependem do que o MangaDex tiver; sem capítulo PT-BR, o fallback de idioma vem rotulado. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.luzmanga.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.luzmanga_1.0.9_iphoneos-arm.deb) |
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/luzmanga.svg" width="48" alt="LuzManga para iPad"> | **LuzManga para iPad** 1.0.1<br>`dev.mqii.luzmanga.ipad` | Versão separada para iPad (iOS 8.4.1/9.3.5): mesma interface, tela grande, rotação nas 4 orientações, animações leves, MangaDex PT-BR e EPUB/TXT teus.<br>⚠️ Execução no iPad ainda não provada em aparelho real. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.luzmanga.ipad.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.luzmanga.ipad_1.0.1_iphoneos-arm.deb) |
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/luzcord.svg" width="48" alt="LuzCord"> | **LuzCord** 1.3.0<br>`dev.mqii.luzcord` | Cliente leve e não-oficial com login por e-mail e senha (2FA quando a conta tem; captcha cai pro login por token) e conversa profissional: bolhas com horário/agrupamento, não lidas/menções, digitando, reações, busca, DMs recentes, canais por categoria, amigos e ajustes.<br>⚠️ Senha nunca guardada; só o token fica no iPod, nunca enviado para a mqii — não compartilhe teu token. Cliente de terceiros pode violar os termos do serviço e pôr a conta em risco; prefira conta secundária. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.luzcord.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.luzcord_1.3.0_iphoneos-arm.deb) |
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/correioskeuo.svg" width="48" alt="Correio skeuo"> | **Correio skeuo** 1.0.0<br>`dev.mqii.correioskeuo` | Cliente de e-mail (Gmail) com aparência skeuomórfica fiel ao iOS 6 e arte própria, sem marca do Gmail: caixas, entrada, leitura, responder, arquivar, excluir, busca e envio, TLS moderno embutido.<br>⚠️ Login guiado com senha de app do Google digitada só no aparelho — exige 2SV ligado na conta. Sem push; anexo ainda só como clipe. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.correioskeuo.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.correioskeuo_1.0.0_iphoneos-arm.deb) |
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/claude.svg" width="48" alt="Muse"> | **Muse** 0.3.0<br>`dev.mqii.muse` | Chat do Muse no visual skeuomórfico do Mensagens do iOS 6, pela rota Muse Mail (mqii@muse.ai) — sem Google e sem 2SV.<br>⚠️ Precisa de conta de e-mail tua (preset GMX, senha comum só no aparelho, POP3/IMAP ligado) com o endereço verificado no Muse Mail. Resposta em minutos, não instantânea. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.muse.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.muse_0.3.0_iphoneos-arm.deb) |
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/luzboard.svg" width="48" alt="LuzBoard"> | **LuzBoard** 1.0<br>`dev.mqii.luzboard` | Temas completos estilo DreamBoard: OneUI 7, AOSP e iOS 18 mudando a tela inicial inteira (wallpaper, relógio, grade, dock e gaveta/Buscar), com arte nossa.<br>⚠️ ⚠️ Experimental e perigoso, estacionado: já crashou a SpringBoard no iPod real (Apple logo). Usa por último, sabendo resgatar (safe mode/remover), ou nem instala por enquanto. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.luzboard.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.luzboard_1.0_iphoneos-arm.deb) |
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/luztube.svg" width="48" alt="LuzTube"> | **LuzTube** 1.0.4<br>`dev.mqii.luztube` | Cliente leve e não-oficial de vídeos: início, busca, inscritos, comentários, relacionados, canal, mini-player e continuar assistindo, em 360p (240/480 quando há formato progressivo).<br>⚠️ Login por código de dispositivo (google.com/device): a senha nunca é digitada no iPod e os tokens ficam só no aparelho. Vídeo sem formato progressivo, com idade/login exigidos, não toca. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.luztube.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.luztube_1.0.4_iphoneos-arm.deb) |
| <img src="https://raw.githubusercontent.com/mqii-dev/mqii-cydia/main/icons/luzweb.svg" width="48" alt="LuzWeb"> | **LuzWeb** 1.0.2<br>`dev.mqii.luzweb` | Navegador remoto: um Chromium moderno roda no servidor no teu PC em casa e o iPod mostra os frames e manda toques/teclado, abrindo páginas atuais sem estourar os 256 MB.<br>⚠️ Exige o servidor LuzWeb ligado no PC, na mesma Wi-Fi de casa. Ligação sem TLS: só rede de casa e não digitar senha de banco. | [Detalhes](https://mqii-dev.github.io/mqii-cydia/depictions/dev.mqii.luzweb.html) · [.deb](https://mqii-dev.github.io/mqii-cydia/pool/dev.mqii.luzweb_1.0.2_iphoneos-arm.deb) |

> Honestidade: o que só o aparelho/conta prova está dito em cada pacote
> acima — sem leitura real, nenhum app inventa bateria, estado ou
> resultado. O LuzBoard 1.0 está estacionado como experimental/perigoso.

Código-fonte em `source/` quando aplicável. Arte própria, sem assets
Samsung/Google/Apple/Discord/Spotify/YouTube. Feito por mqii e Muse AI.
