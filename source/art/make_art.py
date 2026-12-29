#!/usr/bin/env python3
"""Arte propria do LuzBuds: desenho vetorial simples (PIL) de fones brancos
em estojo aberto, inspirado genericamente no formato de earbuds TWS.
Nenhuma imagem da Samsung e usada ou copiada."""
from PIL import Image, ImageDraw, ImageFilter

S = 4  # supersampling

def rounded(d, box, r, **kw):
    d.rounded_rectangle([c * S for c in box], radius=r * S, **kw)

def ellipse(d, box, **kw):
    d.ellipse([c * S for c in box], **kw)

def draw_bud(d, cx, cy, flip):
    # corpo arredondado branco com sombra suave e ponta de silicone
    shadow = (176, 168, 205, 255)
    body = (250, 250, 253, 255)
    edge = (205, 202, 220, 255)
    tip = (232, 230, 242, 255)
    ellipse(d, (cx - 34, cy - 30, cx + 34, cy + 38), fill=shadow)
    ellipse(d, (cx - 36, cy - 34, cx + 32, cy + 34), fill=body, outline=edge, width=2 * S)
    # ponta (eartip) para dentro
    tx = cx + (26 if flip else -52)
    ellipse(d, (tx, cy - 14, tx + 26, cy + 14), fill=tip, outline=edge, width=2 * S)
    # brilho
    ellipse(d, (cx - 24, cy - 28, cx - 4, cy - 12), fill=(255, 255, 255, 255))
    # sensor / ponto de contato dourado
    ellipse(d, (cx - 4, cy + 18, cx + 6, cy + 28), fill=(216, 178, 92, 255))

def make_hero(path, w=560, h=380):
    img = Image.new("RGBA", (w * S, h * S), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    # tampa aberta atras
    rounded(d, (110, 28, 450, 190), 70, fill=(238, 237, 246, 255),
            outline=(198, 194, 216, 255), width=3 * S)
    rounded(d, (132, 48, 428, 172), 56, fill=(44, 40, 64, 255))
    # base do estojo
    rounded(d, (92, 168, 468, 348), 64, fill=(252, 252, 255, 255),
            outline=(198, 194, 216, 255), width=3 * S)
    rounded(d, (112, 184, 448, 300), 48, fill=(52, 47, 76, 255))
    # fones dentro
    draw_bud(d, 205, 238, flip=False)
    draw_bud(d, 355, 238, flip=True)
    # LED verde
    ellipse(d, (272, 316, 288, 332), fill=(74, 222, 128, 255))
    img = img.resize((w, h), Image.LANCZOS)
    img.save(path)
    print(path, img.size)

def make_icon(path, size=144):
    img = Image.new("RGBA", (size * S, size * S), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    # fundo violeta arredondado (iOS 6 aplica mascara, mas ja vem bonito)
    for y in range(size * S):
        t = y / (size * S)
        c = (int(88 + 40 * t), int(60 + 20 * t), int(180 - 30 * t), 255)
        d.line([(0, y), (size * S, y)], fill=c)
    # dois fones brancos simples
    for cx, flip in ((50, False), (94, True)):
        ellipse(d, (cx - 20, 44, cx + 20, 92), fill=(252, 252, 255, 255))
        tx = cx + (14 if flip else -30)
        ellipse(d, (tx, 58, tx + 16, 78), fill=(230, 228, 244, 255))
        ellipse(d, (cx - 3, 80, cx + 5, 88), fill=(216, 178, 92, 255))
    img = img.resize((size, size), Image.LANCZOS)
    img.save(path)
    print(path, img.size)

if __name__ == "__main__":
    import sys, os
    out = sys.argv[1] if len(sys.argv) > 1 else "."
    make_hero(os.path.join(out, "buds-hero.png"))
    make_hero(os.path.join(out, "buds-hero@2x.png"), 1120, 760)
    make_icon(os.path.join(out, "Icon.png"), 72)
    make_icon(os.path.join(out, "Icon@2x.png"), 144)
