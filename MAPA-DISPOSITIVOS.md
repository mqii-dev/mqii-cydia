# Mapa de dispositivos — tweaks mqii (2026-12-31)

Pedido do Luiz: iPhone 4, 4s, 5; iPod touch 2, 3, 4, 5; iPad 1, 2, mini 1.
Nada publicado por este mapa; originais intactos; gate 2x em qualquer pacote novo.

## Dispositivos

| Aparelho | iOS máx. | RAM | CPU | Tela |
|---|---|---|---|---|
| iPhone 4 | 7.1.2 | 512 MB | armv7 | 640×960 |
| iPhone 4s | 9.3.5/9.3.6 | 512 MB | armv7 | 640×960 |
| iPhone 5 | 10.3.3 | 1 GB | armv7s | 640×1136 |
| iPod touch 2 | 4.2.1 | 128 MB | armv6 | 320×480 |
| iPod touch 3 | 5.1.1 | 256 MB | armv7 | 320×480 |
| iPod touch 4 | 6.1.6 | 256 MB | armv7 | 640×960 |
| iPod touch 5 | 9.3.5 | 512 MB | armv7 | 640×1136 |
| iPad 1 | 5.1.1 | 256 MB | armv7 | 768×1024 |
| iPad 2 | 9.3.5 | 512 MB | armv7 | 768×1024 |
| iPad mini 1 | 9.3.5 | 512 MB | armv7 | 768×1024 |

## O que já cobre (conferido nos .deb, 2026-12-31)

- **Pacotes iOS 6** (firmware >=6.0, <<7.0, armv7): LuzBuds 2.3.3 + Widget,
  SixifyPlus 1.1.7, LuzManga 1.0.9, LuzCord 1.4.0, LuzTube 1.0.4,
  LuzWeb 1.0.2, LuzBoard 1.0, Correio skeuo 1.0.0, Muse 0.3.2.
  Cobrem iPod touch 4 (6.1.6) e qualquer aparelho parado no iOS 6
  (iPhone 4/4s/5, iPod 5, iPad 2/mini 1 em 6.x).
- **Pacotes .ipad 8/9** (firmware >=8.0, <<10.0, fat armv7+arm64,
  UIDeviceFamily [1,2] exceto LuzMangaPad [2]): LuzCordPad, MusePad,
  CorreioSkeuoPad, LuzTubePad, LuzWebPad, LuzBudsPad, SixifyPlus iPad,
  LuzBoard iPad inerte. Apesar do nome, já instalam e rodam layout por
  bounds em **iPhone 4s (8.4.1/9.3.5), iPod touch 5 (9.3.5), iPad 2 e
  mini 1 (8.4.1/9.3.5)** e iPhone 5 se estiver em iOS 8/9.
  Execução nesses aparelhos: não provada (só o mini 1 do Luiz testa).
- **Faxina 1.0.0**: firmware >=6.0 sem teto, fat, família [1,2] —
  cobre iOS 6, 7, 8, 9 e 10 no papel; catálogo tem itens 6 e 8/9.

## Lacunas e pacotes separados necessários

1. **iPhone 5 no iOS 10.3.3** — pacotes .ipad param em <<10.0.
   Viável: pacote .ios10 separado (ou estender teto com reteste) —
   armv7 roda, mas iOS 10 muda sandbox/entitlements e Cydia é 32-bit;
   SixifyPlus/LuzBoard (substrate) precisam de hooks conferidos no 10.
   Prioridade média: é o único aparelho da lista fora do alcance hoje
   no iOS máximo.
2. **LuzMangaPad família [2]** — não instala em iPhone/iPod 8/9.
   Viável fácil: pacote universal ou liberar família com layout phone.
3. **iPhone 4 / iOS 7.1.2** — nenhum pacote cobre 7.x (6 para em <<7,
   8/9 começa em 8). Viável: linha .ios7 separada reaproveitando o
   código iOS 6 (armv7, 512 MB, tela igual ao iPod 4): LuzCord,
   LuzManga, Correio, Muse, LuzTube, LuzWeb, LuzBuds. TLS embutido
   já resolve; widget NC do iOS 7 é outro formato (Today), Sixify
   base e LuzBoard precisam de conferência de hooks no 7.
4. **iPod touch 3 / iPad 1 — iOS 5.1.1** — outro mundo parcial:
   armv7 ok, mas sem Auto Layout moderno, APIs iOS 6+ ausentes,
   256 MB, tela 320×480 sem retina no iPod 3. Linha .ios5 separada,
   só apps leves: LuzManga (leitor simples), Correio/Muse (texto),
   Faxina (catálogo 5). LuzCord/LuzTube provavelmente pesados/lentos;
   Discord/YouTube podem recusar cliente antigo — parede provável.
5. **iPod touch 2 — iOS 4.2.1, armv6, 128 MB** — parede honesta pra
   quase tudo: precisa compilar armv6, sem ARC moderno, TLS 1.2+
   embutido pesa, 128 MB. Só faria sentido um app mínimo (ex.:
   leitor de texto/LuzManga local sem rede). Não prometer.

## Prioridade sugerida

1. Relabelar/testar .ipad como universais 8/9 (4s, iPod 5, iPad 2) —
   zero código, só selos honestos e teste.
2. LuzManga universal 8/9 (família [1,2]).
3. Linha iOS 7 (iPhone 4) reaproveitando código iOS 6.
4. iPhone 5/iOS 10.3.3 pacote separado.
5. iOS 5.1.1 só apps leves; iPod touch 2 fora, salvo app mínimo.
