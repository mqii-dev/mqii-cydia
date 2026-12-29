# mqii-cydia

Repositório Cydia da **mqii** para iOS antigo (iPod touch 4 / iOS 6.1.6).

## Adicionar no Cydia

Fontes → Editar → Adicionar:

```
https://mqii-dev.github.io/mqii-cydia/
```

## Pacotes

- **LuzBuds** (`dev.mqii.luzbuds`) — gerenciador do Galaxy Buds2 (SM-R177):
  bateria esquerdo/direito/caixa, ANC, som ambiente, equalizador, alertas
  de bateria fraca separados por componente e diagnóstico Bluetooth.
- **LuzBuds Widget** (`dev.mqii.luzbuds.widget`) — widget da Central de
  Notificações do iOS 6 com a bateria dos fones e da caixa.

> Honestidade: o canal SPP/RFCOMM dos Buds2 ainda precisa ser provado no
> aparelho. Sem leitura real, o app não inventa bateria nem estado; o
> diagnóstico embutido despeja os seletores Bluetooth do sistema para a
> próxima iteração. O Buds2 não tem normalização de volume nem EQ de bandas.

Código-fonte em `source/`. Protocolo aprendido do GalaxyBudsClient
(GPL-3.0, apenas referência de IDs/formato; código próprio). Arte própria,
sem imagens da Samsung. Feito por mqii e Muse AI.
