/* LuzBuds - protocolo SPP Samsung Galaxy Buds2 (SM-R177).
 * Implementacao propria a partir de fatos de protocolo documentados
 * publicamente (GalaxyBudsClient, GPL-3.0, usado apenas como referencia
 * de IDs/formato; nenhum codigo copiado). Credito no LEIA-ME.
 *
 * Pacote: FD | header_lo header_hi | msg_id | payload | crc_lo crc_hi | DD
 * header: bits 0-9 tamanho (1 + payload + 2), bit 12 tipo
 *         (0 = host->fones, 1 = fones->host), bit 13 fragmento.
 * CRC-16/XMODEM (poly 0x1021, init 0) sobre msg_id+payload, LE.
 */
#ifndef BUDS_PROTOCOL_H
#define BUDS_PROTOCOL_H

typedef unsigned char bp_u8;
typedef unsigned short bp_u16;

#define BP_UUID "2e73a4ad-332d-41fc-90e2-16bef06523f2"

#define BP_MSG_ACK 66
#define BP_MSG_STATUS_UPDATED 96
#define BP_MSG_EXTENDED_STATUS 97
#define BP_MSG_NOISE_ONE_EARBUD 111
#define BP_MSG_NOISE_CONTROL 120
#define BP_MSG_HOLD_CYCLE 121
#define BP_MSG_AMBIENT_CUSTOM 130
#define BP_MSG_AMBIENT_VOLUME 132
#define BP_MSG_EQUALIZER 134
#define BP_MSG_MANAGER_INFO 136
#define BP_MSG_BALANCE 143
#define BP_MSG_TOUCH_LOCK 144
#define BP_MSG_HOLD_ACTION 146
#define BP_MSG_EDGE_DOUBLE_TAP 149
#define BP_MSG_FIND_START 160
#define BP_MSG_FIND_STOP 161
#define BP_MSG_FIND_MUTE 162
#define BP_MSG_FIND_UPDATE 163
#define BP_MSG_FIND_START_WEARING 166

/* noise control (msg 120) */
#define BP_NOISE_OFF 0
#define BP_NOISE_ANC 1
#define BP_NOISE_AMBIENT 2
/* equalizer (msg 134) */
#define BP_EQ_NORMAL 0
#define BP_EQ_BASS 1
#define BP_EQ_SOFT 2
#define BP_EQ_DYNAMIC 3
#define BP_EQ_CLEAR 4
#define BP_EQ_TREBLE 5
/* hold actions (msg 146) */
#define BP_HOLD_VOICE 1
#define BP_HOLD_NOISE 2
#define BP_HOLD_VOLUME 3
#define BP_HOLD_SPOTIFY 4

static bp_u16 bp_crc16(const bp_u8 *data, int len) {
    bp_u16 crc = 0;
    int i, bit;
    for (i = 0; i < len; i++) {
        crc ^= (bp_u16)data[i] << 8;
        for (bit = 0; bit < 8; bit++)
            crc = (crc & 0x8000) ? (bp_u16)((crc << 1) ^ 0x1021)
                                 : (bp_u16)(crc << 1);
    }
    return crc;
}

/* Monta pacote host->fones. Retorna tamanho total ou 0 se nao couber. */
static int bp_build(bp_u8 msg_id, const bp_u8 *payload, int payload_len,
                    bp_u8 *out, int out_cap) {
    int size_field, total, i;
    bp_u16 crc;
    if (payload_len < 0 || payload_len > 200) return 0;
    size_field = 1 + payload_len + 2;
    total = 1 + 2 + 1 + payload_len + 2 + 1;
    if (total > out_cap) return 0;
    out[0] = 0xFD;
    out[1] = (bp_u8)(size_field & 0xFF);
    out[2] = (bp_u8)((size_field >> 8) & 0x03); /* tipo 0, sem fragmento */
    out[3] = msg_id;
    for (i = 0; i < payload_len; i++) out[4 + i] = payload[i];
    crc = bp_crc16(out + 3, 1 + payload_len);
    out[4 + payload_len] = (bp_u8)(crc & 0xFF);
    out[5 + payload_len] = (bp_u8)(crc >> 8);
    out[6 + payload_len] = 0xDD;
    return total;
}

typedef struct {
    int valid;
    int revision;
    int battery_left;   /* -1 desconhecido */
    int battery_right;
    int battery_case;
    int charging_left, charging_right, charging_case;
    int placement_left, placement_right; /* 0 desc,1 usando,2 ocioso,3 estojo,4 fechado */
    int equalizer;      /* -1 desconhecido */
    int noise_mode;     /* -1 desconhecido */
    int ambient_volume; /* -1 desconhecido */
    int touch_locked;   /* -1 desconhecido, 1 bloqueado */
    int hold_left, hold_right;
    int balance;        /* 0..32, centro 16, -1 desconhecido */
} BpStatus;

/* Parse do payload da msg 97 (extended) ou 96 (curta). */
static void bp_parse_status(bp_u8 msg_id, const bp_u8 *p, int len, BpStatus *s) {
    int i;
    BpStatus empty = {0};
    *s = empty;
    s->battery_left = s->battery_right = s->battery_case = -1;
    s->equalizer = s->noise_mode = s->ambient_volume = -1;
    s->touch_locked = -1; s->hold_left = s->hold_right = -1; s->balance = -1;
    s->placement_left = s->placement_right = -1;
    if (!p || len < 1) return;
    if (msg_id == BP_MSG_EXTENDED_STATUS) {
        s->revision = p[0];
        if (len > 2) s->battery_left = p[2];
        if (len > 3) s->battery_right = p[3];
        if (len > 6) {
            s->placement_left = (p[6] >> 4) & 0x0F;
            s->placement_right = p[6] & 0x0F;
        }
        if (len > 7) s->battery_case = p[7];
        if (len > 9) s->equalizer = p[9];
        if (len > 10) s->touch_locked = (p[10] & 0x01) ? 0 : 1;
        if (len > 11) {
            s->hold_left = (p[11] >> 4) & 0x0F;
            s->hold_right = p[11] & 0x0F;
        }
        if (len > 12) s->noise_mode = p[12];
        if (len > 23) s->ambient_volume = p[23];
        if (len > 25) s->balance = p[25];
        if (len > 36 && s->revision >= 10) {
            s->charging_left = (p[36] >> 4) & 1;
            s->charging_right = (p[36] >> 2) & 1;
            s->charging_case = p[36] & 1;
        }
        s->valid = 1;
    } else if (msg_id == BP_MSG_STATUS_UPDATED) {
        if (len > 1) s->battery_left = p[1];
        if (len > 2) s->battery_right = p[2];
        if (len > 5) {
            s->placement_left = (p[5] >> 4) & 0x0F;
            s->placement_right = p[5] & 0x0F;
        }
        if (len > 6) s->battery_case = p[6];
        if (len > 7) {
            s->charging_left = (p[7] >> 4) & 1;
            s->charging_right = (p[7] >> 2) & 1;
            s->charging_case = p[7] & 1;
        }
        s->valid = 1;
    }
    (void)i;
}

/* Parser incremental de stream: alimenta bytes, chama callback por pacote
 * valido (CRC conferido). Retorna bytes consumidos. */
typedef void (*BpPacketFn)(bp_u8 msg_id, const bp_u8 *payload, int len, void *ctx);
typedef struct {
    bp_u8 buf[512];
    int len;
} BpStream;

static void bp_stream_feed(BpStream *st, const bp_u8 *data, int len,
                           BpPacketFn fn, void *ctx) {
    int i;
    for (i = 0; i < len; i++) {
        if (st->len >= (int)sizeof(st->buf)) st->len = 0;
        st->buf[st->len++] = data[i];
        /* tenta extrair pacotes */
        for (;;) {
            int start = -1, j, size_field, total;
            bp_u16 want, got;
            for (j = 0; j < st->len; j++) if (st->buf[j] == 0xFD) { start = j; break; }
            if (start < 0) { st->len = 0; break; }
            if (start > 0) {
                int k; for (k = 0; k < st->len - start; k++) st->buf[k] = st->buf[start + k];
                st->len -= start;
            }
            if (st->len < 4) break;
            size_field = st->buf[1] | ((st->buf[2] & 0x03) << 8);
            total = 1 + 2 + size_field + 1;
            if (size_field < 3 || total > (int)sizeof(st->buf)) {
                /* cabecalho invalido: descarta o FD e ressincroniza */
                int k; for (k = 0; k < st->len - 1; k++) st->buf[k] = st->buf[k + 1];
                st->len--; continue;
            }
            if (st->len < total) {
                /* ressincroniza se houver um pacote completo mais adiante */
                int j2, dropped = 0;
                for (j2 = 1; j2 + 4 <= st->len; j2++) {
                    int sf2, tot2;
                    if (st->buf[j2] != 0xFD) continue;
                    sf2 = st->buf[j2 + 1] | ((st->buf[j2 + 2] & 0x03) << 8);
                    tot2 = 1 + 2 + sf2 + 1;
                    if (sf2 < 3 || tot2 > (int)sizeof(st->buf)) continue;
                    if (j2 + tot2 > st->len) continue;
                    if (st->buf[j2 + tot2 - 1] != 0xDD) continue;
                    if ((bp_u16)(st->buf[j2 + tot2 - 3] |
                                 (st->buf[j2 + tot2 - 2] << 8)) !=
                        bp_crc16(st->buf + j2 + 3, sf2 - 2)) continue;
                    { int k; for (k = 0; k < st->len - j2; k++)
                          st->buf[k] = st->buf[j2 + k]; }
                    st->len -= j2; dropped = 1; break;
                }
                if (dropped) continue;
                break;
            }
            if (st->buf[total - 1] != 0xDD) {
                int k; for (k = 0; k < st->len - 1; k++) st->buf[k] = st->buf[k + 1];
                st->len--; continue;
            }
            want = (bp_u16)(st->buf[total - 3] | (st->buf[total - 2] << 8));
            got = bp_crc16(st->buf + 3, size_field - 2);
            if (want == got && fn)
                fn(st->buf[3], st->buf + 4, size_field - 3, ctx);
            {
                int k; for (k = 0; k < st->len - total; k++) st->buf[k] = st->buf[total + k];
                st->len -= total;
            }
        }
    }
}

#endif
