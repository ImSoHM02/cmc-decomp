#include "common.h"
#include "game/script.h"
#include "game/battle.h"
#include "game/options.h"

/* Event-script opcode handlers: the script variables (D_004935B0), the event windows of the
 * object at D_00493880 and the battle screen's start (docs/game-engine.md, "Event scripts").
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* The sound driver's state at D_0049BB80 (view): the sound on each of five channels (bit 15: a
 * streamed one). */
typedef struct UnkSoundState {
    /* 0x000 */ char pad000[0x4AA];
    /* 0x4AA */ u16 slots[5];
} UnkSoundState;

/* The record D_0049BF34 points to (view). */
typedef struct UnkSong {
    /* 0x00 */ char pad00[0xE];
    /* 0x0E */ u16 unk0E;
} UnkSong;

extern "C" {

extern UnkSoundState D_0049BB80;
extern UnkSong *D_0049BF34;
extern u16 D_0049BF46;
extern u16 D_0049C02A[5];
extern u8 D_0049BD87;
extern u32 *D_0049BD8C;
extern u32 D_0049BD90[];
extern u32 D_0049BE90[];
extern u16 D_00486650;
extern u8 D_0048FDB1;
extern u8 D_0048FDB4;
extern u16 D_0048FDB8;
extern u8 D_0048FDBC;
extern s16 D_0048FF40;
extern u8 D_0048FF28;

extern s32 (*jtbl_00416070[])(void);
extern s32 (*jtbl_004160F0[])(void);
extern s32 (*jtbl_00416100[])(void);
extern s32 (*jtbl_00441450[])(void);

/* The event windows' object: a word per window id (0x5D, 0x5E: the two side windows). */
extern s32 *D_00493880;
extern s32 D_00503068;

void func_002DE600(u8 arg0);
void func_002DE720(s32 step);
s32 func_002DE5B0(s32 arg0, s32 arg1);
void func_002DEC90(s32 *obj, s32 id, u8 *text);
void func_002DEDC0(s32 *obj, s32 id);
void func_002DF200(s32 *obj, u8 a, u8 b);
s32 func_002DF250(s32 *obj, u8 a, u8 b);
void func_002DF2B0(s32 *obj, s32 id, s32 b);
s32 func_002DF2F0(s32 *obj, s32 id);
s32 func_002DF330(s32 *obj, s32 id);
s32 func_002DF3A0(s32 *obj, s32 id);
s32 func_002DF430(s32 *obj, s32 a, s32 b);
s32 func_002B75F0(s32 range);
u16 func_003189D0(u16 first, u16 count);
void func_00318DD0(void);
s32 func_0032E310(s32 code, s32 start);
void func_003187D0(u16 flag);
void func_002FDCB0(s32 arg0);
s32 func_002FDD20(u8 group, u8 song);
void func_002FE590(u32 command);
s32 func_002FE610(void);
void func_002FE770(void);
void func_002FE830(s32 channel);
s32 func_00318890(u16 flag);
void func_002FED90(u32 sound, u8 volume);
void func_002FF0F0(u32 sound);
void func_002FF220(void);
void func_002FF330(u32 sound, u8 a, u8 b, f32 volume);
void func_002FF500(u32 sound, u16 time);
void func_002FF680(void);
void func_002FF750(u32 sound, s32 a, u8 b, u8 c, u8 d, u16 e);
void func_002FF8B0(void);
void func_002FF910(void);
s32 func_002FF960(void);
void func_002FFAC0(void);
void func_00303B00(u32 sound, f32 *pos, u8 a, u8 b, f32 near, f32 far);
void func_00303C40(u32 sound);
void func_00303D40(u32 sound, f32 *pos, s32 a, f32 volume);
s32 func_002F5850(void); s32 func_002F5880(void); s32 func_002F58B0(void); s32 func_002F58E0(void);
s32 func_002F59A0(void); s32 func_002F5BE0(void); s32 func_002F5D50(void); s32 func_002F5FA0(void);
s32 func_002F6060(void); s32 func_002F6120(void); s32 func_002F6210(void); s32 func_002F6390(void);
s32 func_002F6510(void); s32 func_002F6620(void); s32 func_002F6640(void); s32 func_002F66A0(void);
s32 func_002F6740(void); s32 func_002F6790(void); s32 func_002F67F0(void); s32 func_002F6850(void);
s32 func_002F68C0(void); s32 func_002F6930(void); s32 func_002F69B0(void); s32 func_002F6A70(void);
s32 func_002F6B20(void); s32 func_002F6BF0(void); s32 func_002F6C90(void); s32 func_002F6D40(void);
s32 func_002F6DD0(void); s32 func_002F6E00(void); s32 func_002F6FB0(void); s32 func_002F7050(void);
s32 func_002F70C0(void); s32 func_002F71B0(void); s32 func_002F72B0(void); s32 func_002F7480(void);
s32 func_002F7570(void); s32 func_002F75A0(void); s32 func_002F75C0(void); s32 func_002F75E0(void);
s32 func_002F76B0(void); s32 func_002F77D0(void); s32 func_002F7830(void); s32 func_002F79D0(void);
s32 func_002F7A30(void); s32 func_002F7A50(void); s32 func_002F7A70(void); s32 func_002F7B00(void);
s32 func_002F7C10(void); s32 func_002F7D10(void); s32 func_002F7D60(void); s32 func_002F7E50(void);
s32 func_002F7F00(void); s32 func_002F7F90(void); s32 func_002F8020(void); s32 func_002F80B0(void);
s32 func_002F8190(void); s32 func_002F8250(void); s32 func_002F8260(void); s32 func_002F8270(void);
s32 func_002F82B0(void); s32 func_002F8440(void); s32 func_002F8470(void); s32 func_002F8620(void);

}

s32 func_002F5850(void) {
    func_002DE600(D_0048FD40.args[1]);
    D_0048FD40.pos = 3;
    return 1;
}

s32 func_002F5880(void) {
    func_002DE720(1);
    D_0048FD40.pos = 2;
    return 1;
}

s32 func_002F58B0(void) {
    func_002DE720(-1);
    D_0048FD40.pos = 2;
    return 1;
}

/* Sets variable DA2 to a 16-bit operand, read as game flags (DA3 bits 3-7 the count) or as a
 * variable number (DA3 bit 2) when asked. */
s32 func_002F58E0(void) {
    s32 *var = &D_004935B0[D_0048FD40.args[1]];
    s32 count = (u8)((D_0048FD40.args[2] & 0xF8) >> 3);
    s32 indirect = (u8)((D_0048FD40.args[2] & 4) >> 2);
    u32 value = (D_0048FD40.args[4] << 8) | D_0048FD40.args[3];

    if (count != 0) {
        value = func_003189D0(value, (u8)count);
    }
    if (indirect != 0) {
        value = D_004935B0[value];
    }
    *var = value;
    D_0048FD40.pos = 6;
    return 1;
}

#ifdef NON_MATCHING
/* Combines variable DA2 with an operand: DA3 is the operation. */
s32 func_002F59A0(void) {
    s32 *var = &D_004935B0[D_0048FD40.args[1]];
    u8 op = D_0048FD40.args[2];
    s32 count = (u8)((D_0048FD40.args[3] & 0xF8) >> 3);
    s32 indirect = (u8)((D_0048FD40.args[3] & 4) >> 2);
    u32 value = (D_0048FD40.args[5] << 8) | D_0048FD40.args[4];

    if (count != 0) {
        value = func_003189D0(value, (u8)count);
    }
    if (indirect != 0) {
        value = D_004935B0[value];
    }
    switch (op) {
    case 0x00:
        *var = *var + value;
        break;
    case 0x01:
        *var = *var - value;
        break;
    case 0x02:
        *var = *var * value;
        break;
    case 0x03:
        *var = *var / value;
        break;
    case 0x04:
        *var = *var % value;
        break;
    case 0x80:
        *var = *var | value;
        break;
    case 0x81:
        *var = *var & value;
        break;
    case 0x82:
        *var = *var | value;
        *var = !*var;
        break;
    case 0x83:
        *var = *var & value;
        *var = !*var;
        break;
    case 0x84:
        *var = *var ^ value;
        break;
    case 0x40:
        *var = *var * value / 100;
        break;
    }
    D_0048FD40.pos = 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F59A0);
#endif

#ifdef NON_MATCHING
/* Adds a signed operand to variable DA2, then clamps (DA9 bit 0) or wraps (bit 1) it to a range;
 * DA9 bits 5-7 read the operands from variables. */
s32 func_002F5BE0(void) {
    s32 *var = &D_004935B0[D_0048FD40.args[1]];
    s32 add = (s16)(D_0048FD40.args[2] | (D_0048FD40.args[3] << 8));
    s32 lo = (s16)(D_0048FD40.args[4] | (D_0048FD40.args[5] << 8));
    s32 hi = (s16)(D_0048FD40.args[6] | (D_0048FD40.args[7] << 8));
    s32 flags = D_0048FD40.args[8];

    if (flags & 0x20) {
        add = D_004935B0[add];
    }
    if (flags & 0x40) {
        lo = D_004935B0[lo];
    }
    if (flags & 0x80) {
        hi = D_004935B0[hi];
    }
    *var += add;
    if (flags & 1) {
        if (*var < lo) {
            *var = lo;
        }
        if (hi < *var) {
            *var = hi;
        }
    }
    if (flags & 2) {
        if (*var < lo) {
            *var = hi - (lo - *var) + 1;
        }
        if (hi < *var) {
            *var = lo + (*var - hi) - 1;
        }
    }
    D_0048FD40.pos = 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F5BE0);
#endif

#ifdef NON_MATCHING
/* Compares variable DA2 with an operand (DA3 the test) and jumps on a match. */
s32 func_002F5D50(void) {
    s32 hit = 0;
    u8 op = D_0048FD40.args[2];
    u32 cur = D_004935B0[D_0048FD40.args[1]];
    s32 count = (u8)((D_0048FD40.args[3] & 0xF8) >> 3);
    s32 indirect = (u8)((D_0048FD40.args[3] & 4) >> 2);
    u32 value = (D_0048FD40.args[7] << 24) | (D_0048FD40.args[6] << 16) | (D_0048FD40.args[4] | (D_0048FD40.args[5] << 8));

    if (count != 0) {
        value = func_003189D0(value, (u8)count);
    }
    if (indirect != 0) {
        value = D_004935B0[value];
    }
    switch (op) {
    case 0x00:
        if (cur == value) {
            hit = 1;
        }
        break;
    case 0x01:
        if (cur != value) {
            hit = 1;
        }
        break;
    case 0x10:
        if (cur < value) {
            hit = 1;
        }
        break;
    case 0x11:
        if (cur <= value) {
            hit = 1;
        }
        break;
    case 0x20:
        if (cur > value) {
            hit = 1;
        }
        break;
    case 0x21:
        if (cur >= value) {
            hit = 1;
        }
        break;
    case 0x30:
        if (cur | value) {
            hit = 1;
        }
        break;
    case 0x31:
        if (cur & value) {
            hit = 1;
        }
        break;
    case 0x32:
        if (!(cur | value)) {
            hit = 1;
        }
        break;
    case 0x33:
        if (!(cur & value)) {
            hit = 1;
        }
        break;
    case 0x34:
        if (cur ^ value) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        return func_002DE5B0(0, 9);
    }
    D_0048FD40.pos = 11;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F5D50);
#endif

#ifdef NON_MATCHING
/* A jump table on variable DA2 over the range DA3-DA4 to DA5-DA6 (2-byte entries). */
s32 func_002F5FA0(void) {
    u32 cur = D_004935B0[D_0048FD40.args[1]];
    u16 hi = (D_0048FD40.args[5] << 8) | D_0048FD40.args[4];
    u16 lo = (D_0048FD40.args[3] << 8) | D_0048FD40.args[2];

    if (cur >= lo && cur <= hi) {
        return func_002DE5B0(cur - lo, 7);
    }
    D_0048FD40.pos = (hi - lo + 1) * 2 + 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F5FA0);
#endif

/* Sets variable DA2 to a random number between two signed operands. */
s32 func_002F6060(void) {
    s32 *var = &D_004935B0[D_0048FD40.args[1]];
    s32 lo = (s16)(D_0048FD40.args[2] | (D_0048FD40.args[3] << 8));
    s32 hi = (s16)(D_0048FD40.args[4] | (D_0048FD40.args[5] << 8));

    if (hi < lo) {
        lo ^= hi;
        hi ^= lo;
        lo ^= hi;
    }
    *var = lo + func_002B75F0(hi - lo + 1);
    D_0048FD40.pos = 7;
    return 1;
}

#ifdef NON_MATCHING
/* Sets variable DA2 to the number of bits set in an operand. */
s32 func_002F6120(void) {
    s32 n = 0;
    s32 *var = &D_004935B0[D_0048FD40.args[1]];
    s32 count = (u8)((D_0048FD40.args[2] & 0xF8) >> 3);
    s32 indirect = (u8)((D_0048FD40.args[2] & 4) >> 2);
    u32 value = (D_0048FD40.args[4] << 8) | D_0048FD40.args[3];

    if (count != 0) {
        value = func_003189D0(value, (u8)count);
    }
    if (indirect != 0) {
        value = D_004935B0[value];
    }
    while (value != 0) {
        n += value & 1;
        value >>= 1;
    }
    *var = n;
    D_0048FD40.pos = 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F6120);
#endif

#ifdef NON_MATCHING
/* A jump table on variable DA2 over a range, counting only the entries whose bit is set in a
 * 32-bit mask (DAB bit 0) or all of them. */
s32 func_002F6210(void) {
    u32 cur = D_004935B0[D_0048FD40.args[1]];
    u32 bits = (D_0048FD40.args[9] << 24) | (D_0048FD40.args[8] << 16) | (D_0048FD40.args[6] | (D_0048FD40.args[7] << 8));
    u16 hi = D_0048FD40.args[4] | (D_0048FD40.args[5] << 8);
    u16 lo;
    s32 i, n;

    if (D_0048FD40.args[10] & 0x80) {
        bits = D_004935B0[bits];
    }
    lo = D_0048FD40.args[2] | (D_0048FD40.args[3] << 8);
    if (cur >= lo && cur <= hi) {
        u32 index = cur - lo;

        for (i = 0, n = 0; i <= hi - lo && bits != 0; i++) {
            if (n == index && (bits & 1)) {
                return func_002DE5B0(i, 12);
            }
            if (!(D_0048FD40.args[10] & 1) || (bits & 1)) {
                n++;
            }
            bits >>= 1;
        }
    }
    D_0048FD40.pos = (hi - lo + 1) * 2 + 12;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F6210);
#endif

#ifdef NON_MATCHING
/* Moves the window [variable DA2, + DA9) so that it holds a value, within a range. */
s32 func_002F6390(void) {
    s32 *var = &D_004935B0[D_0048FD40.args[1]];
    s32 value = (s16)(D_0048FD40.args[2] | (D_0048FD40.args[3] << 8));
    s32 lo = (s16)(D_0048FD40.args[4] | (D_0048FD40.args[5] << 8));
    s32 size = D_0048FD40.args[8];
    s32 hi = (s16)(D_0048FD40.args[6] | (D_0048FD40.args[7] << 8));

    if (D_0048FD40.args[9] & 0x10) {
        value = D_004935B0[value];
    }
    if (D_0048FD40.args[9] & 0x20) {
        lo = D_004935B0[lo];
    }
    if (D_0048FD40.args[9] & 0x40) {
        hi = D_004935B0[hi];
    }
    if (D_0048FD40.args[9] & 0x80) {
        size = D_004935B0[size];
    }
    if (value < lo) {
        *var = lo;
    } else if (hi < value) {
        *var = hi - size + 1;
        if (*var < lo) {
            *var = lo;
        }
    } else if (value < *var) {
        *var = value;
    } else if (value >= *var + size) {
        *var = value - size + 1;
        if (*var < lo) {
            *var = lo;
        }
    }
    D_0048FD40.pos = 11;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F6390);
#endif

/* Reads a byte, halfword or word (DA5: size, bit 4 signed) at index DA4 of the address in
 * variable DA3 into variable DA2. */
s32 func_002F6510(void) {
    s32 *var = &D_004935B0[D_0048FD40.args[1]];
    u32 base = D_004935B0[D_0048FD40.args[2]];
    u32 index = D_0048FD40.args[3];
    s32 kind = D_0048FD40.args[4] & 0x1F;

    if (D_0048FD40.args[4] & 0x80) {
        index = D_004935B0[index];
    }
    switch (kind) {
    case 1:
        *var = *(u8 *)(index + base);
        break;
    case 0x11:
        *var = *(s8 *)(index + base);
        break;
    case 2:
        *var = ((u16 *)base)[index];
        break;
    case 0x12:
        *var = ((s16 *)base)[index];
        break;
    case 4:
        *var = ((u32 *)base)[index];
        break;
    case 0x14:
        *var = ((s32 *)base)[index];
        break;
    default:
        *var = 0;
        break;
    }
    D_0048FD40.pos = 6;
    return 1;
}

s32 func_002F6620(void) {
    func_00318DD0();
    return 1;
}

#ifdef NON_MATCHING
/* Calls the handler for the current sub-opcode (D_0048FDA1); the table is a local copy of
 * D_00416040, which is in the data the image keeps as assembly. */
s32 func_002F6640(void) {
    s32 (*handlers[12])(void) = {
        func_002F66A0, func_002F6740, func_002F6790, func_002F67F0,
        func_002F6850, func_002F68C0, func_002F6930, func_002F69B0,
        func_002F6A70, func_002F6B20, func_002F6BF0, func_002F6C90,
    };

    return handlers[D_0048FD40.args[0]]();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F6640);
#endif

/* Opens window op[0] (0xFF: a free one) with the text at the signed offset op[1..2]. */
s32 func_002F66A0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 id = op[0];
    u8 *text = op + (s16)((op[2] << 8) | op[1]) + 1;

    if (id == 0xFF) {
        id = (u8)func_002DF430(D_00493880, 0x80, 0xFE);
    }
    func_002DEC90(D_00493880, (u8)id, text);
    D_0048FD40.pos += 3;
    return 1;
}

s32 func_002F6740(void) {
    func_002DEDC0(D_00493880, D_0048FD40.code[D_0048FD40.pos]);
    D_0048FD40.pos += 1;
    return 0x81;
}

s32 func_002F6790(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 b = op[1];
    u8 a = op[0];

    func_002DF200(D_00493880, a, b);
    D_0048FD40.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002F67F0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    if (func_002DF250(D_00493880, op[0], op[1]) != 0) {
        D_0048FD40.pos += 2;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F67F0);
#endif

s32 func_002F6850(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    func_002DF2B0(D_00493880, op[0], func_0032E310(op[1], 0));
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_002F68C0(void) {
    if (func_002DF330(D_00493880, func_002DF2F0(D_00493880, D_0048FD40.code[D_0048FD40.pos])) >= 0) {
        return 0x80;
    }
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002F6930(void) {
    s32 window = func_002DF330(D_00493880, func_0032E310(D_0048FD40.code[D_0048FD40.pos], 0));

    if (window >= 0) {
        func_002DEDC0(D_00493880, window);
    }
    D_0048FD40.pos += 1;
    return 0x81;
}

s32 func_002F69B0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 *text;

    func_0032E310(op[0], 0);
    text = op + (s16)((op[2] << 8) | op[1]) + 1;
    if (D_00493880[0x5D] == 0 && !(D_00503068 & 1)) {
        func_002DEC90(D_00493880, 0x5D, text);
        func_002DF2B0(D_00493880, 0x5D, 0x1F);
    }
    D_0048FD40.pos += 3;
    return 1;
}

s32 func_002F6A70(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 *text;

    func_0032E310(op[0], 0);
    text = op + (s16)((op[2] << 8) | op[1]) + 1;
    if (D_00493880[0x5E] == 0) {
        func_002DEC90(D_00493880, 0x5E, text);
        func_002DF2B0(D_00493880, 0x5E, 0x1F);
    }
    D_0048FD40.pos += 3;
    return 1;
}

#ifdef NON_MATCHING
/* Sets the offset to op[1..2] (absolute) plus 3 when window op[0] exists and is open. */
s32 func_002F6B20(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    if (func_002DF3A0(D_00493880, *op) >= 0) {
        s32 window = func_002DF2F0(D_00493880, *op);

        if (func_002DF330(D_00493880, window) != 0) {
            D_0048FD40.pos = (s16)((op[2] << 8) | op[1]);
            D_0048FD40.pos += 3;
            return 1;
        }
    }
    D_0048FD40.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F6B20);
#endif

s32 func_002F6BF0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    if (func_002DF3A0(D_00493880, *op) < 0) {
        s32 window = func_002DF330(D_00493880, func_002DF2F0(D_00493880, *op));

        if (window >= 0) {
            func_002DEDC0(D_00493880, window);
        }
    }
    D_0048FD40.pos += 1;
    return 1;
}

/* Jumps to another script (the signed offset op[2..3] from op + 2) when window op[1] is open
 * (op[0] != 0) or closed (op[0] == 0). */
s32 func_002F6C90(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 jump = 0;

    if (D_00493880[op[1]] != 0) {
        if (op[0] != 0) {
            jump = 1;
        }
    } else if (op[0] == 0) {
        jump = 1;
    }
    if (jump) {
        D_0048FD40.code = op + (s16)((op[3] << 8) | op[2]) + 2;
        D_0048FD40.pos = 0;
    } else {
        D_0048FD40.pos += 4;
    }
    return 1;
}

#ifdef NON_MATCHING
/* Steps the battle screen's start (D_0048FD90); the switch table is data the image keeps as
 * assembly. */
s32 func_002F6D40(void) {
    switch (D_0048FD40.step) {
    case 0:
        func_002FE770();
        func_002FDCB0(0);
    case 1:
    case 2:
    case 3:
    case 4:
        D_0048FD40.step++;
        break;
    case 5:
        D_0048FDB1 = 1;
        D_0048FD40.step++;
        break;
    case 6:
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F6D40);
#endif

s32 func_002F6DD0(void) {
    return jtbl_00416070[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
/* Starts a song: op[0] the group (0xFF with op[1] 0xFF: the battle's own, D_0049D6A8.songGroup/song), op[1]
 * the song, op[2] the volume; sets its heard flag 0x980 + group. */
s32 func_002F6E00(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 song = op[1];
    u8 volume = op[2];
    u8 group = op[0];

    if (D_00493370.skipText) {
        D_0048FD40.pos += 4;
        return 1;
    }
    if ((group | 0x80) == 0xFF && song == 0xFF) {
        group = D_0049D6A8.songGroup;
        song = D_0049D6A8.song;
    }
    D_0048FF40 = (group << 8) | song;
    if (group < 0x80) {
        func_003187D0(group + 0x980);
    } else {
        func_003187D0((group & 0x7F) + 0x980);
    }
    if (func_002FDD20(group, song) == 0) {
        if (func_002FE610() < 5) {
            return 0x80;
        }
        func_002FE590(0x06003C00);
        func_002FE590(0x07000000);
        if (group < 0x80) {
            func_002FE590((group << 8) + 0x02000000 + song);
            func_002FE590((group << 8) + 0x03000000 + song);
        } else {
            func_002FE590((group << 8) + song);
            func_002FE590(song + 0x01000000);
        }
        func_002FE590(volume + 0x04000000);
    }
    D_0048FD40.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F6E00);
#endif

#ifdef NON_MATCHING
/* Sets the tempo (op[0..1], 15 to 0xEF1) and op[2]. */
s32 func_002F6FB0(void) {
    u16 tempo = (D_0048FD40.code[D_0048FD40.pos + 1] << 8) | D_0048FD40.code[D_0048FD40.pos];
    u8 b = D_0048FD40.code[D_0048FD40.pos + 2];

    if (tempo > 0xEF1) {
        tempo = 0xEF1;
    }
    if (tempo < 0xF) {
        tempo = 0xF;
    }
    func_002FE590((tempo << 8) + 0x06000000 + b);
    D_0048FD40.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F6FB0);
#endif

#ifdef NON_MATCHING
s32 func_002F7050(void) {
    u8 volume = D_0048FD40.code[D_0048FD40.pos];

    if (volume >= 0x7F) {
        volume = 0x7E;
    }
    func_002FE590(volume + 0x04000000);
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F7050);
#endif

#ifdef NON_MATCHING
s32 func_002F70C0(void) {
    switch (D_0048FD40.code[D_0048FD40.pos]) {
    case 0:
        if ((D_0049D6A8.songGroup < 0x80 && D_0049BF34->unk0E == 0x84) ||
            (!(D_0049D6A8.songGroup < 0x80) && D_0049BF46 == 0x84)) {
            func_002FE590(0x05000003);
        } else {
            func_002FE590(0x05000002);
        }
        break;
    case 1:
        func_002FE590(0x05000004);
        break;
    case 2:
    case 3:
        break;
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F70C0);
#endif

#ifdef NON_MATCHING
/* Plays sound op[1..2] of bank op[0] (0xFF: the script's, 0xFE: the battle's). */
s32 func_002F71B0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 bank = op[0];
    u16 sound = (op[2] << 8) | op[1];
    s32 kind;

    if (bank == 0xFF) {
        bank = D_0048FDB4;
        sound = D_0048FDB8;
    } else if (bank == 0xFE) {
        bank = D_0049BF58.bank;
        sound = D_0049BF58.sound;
    }
    kind = bank;
    if (func_002FE610() <= 0) {
        return 0x80;
    }
    if (kind >= 0x80) {
        func_002FE590(((kind & 0x7F) << 16) + 0x09000000 + sound);
    } else {
        func_002FE590(((kind & 0x7F) << 16) + 0x08000000 + sound);
    }
    D_0048FD40.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F71B0);
#endif

#ifdef NON_MATCHING
/* Plays sound op[0..1] of bank op[2] (0xFF: the script's, 0xFE: the battle's) at volume op[3]
 * on the channels that hold it. */
s32 func_002F72B0(void) {
    u8 *op = D_0048FD40.pos + D_0048FD40.code;
    u8 bank = op[2];
    u8 volume = op[3];
    u8 a = op[4];
    u8 b = op[5];
    u16 sound = (op[1] << 8) | op[0];
    s32 i;

    if (D_00493370.skipText) {
        D_0048FD40.pos += 6;
        return 1;
    }
    if (bank == 0xFF) {
        sound = D_0048FDB8;
        bank = D_0048FDBC;
    } else if (bank == 0xFE) {
        sound = D_0049BF58.sound;
        bank = D_0049BF58.alt;
    }
    for (i = 0; i < 5; i++) {
        u16 slot = D_0049BB80.slots[i];

        if (slot < 0x8000) {
            if (sound == slot) {
                func_002FED90((sound << 8) | bank, volume);
                break;
            }
        } else if (sound == (slot & 0x7FFF)) {
            func_002FF330(((sound & 0x7FFF) << 8) | bank, a, b, (u32)volume / 127.0f);
        }
    }
    D_0048FD40.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F72B0);
#endif

#ifdef NON_MATCHING
/* Stops sound op[0..1] of bank op[2] (op[3]: the fade time, 0 none). */
s32 func_002F7480(void) {
    u8 *op = D_0048FD40.pos + D_0048FD40.code;
    u8 bank = op[2];
    u16 sound = (op[1] << 8) | op[0];
    s32 i;

    for (i = 0; i < 5; i++) {
        u16 slot = D_0049BB80.slots[i];

        if (slot < 0x8000) {
            if (sound == slot) {
                func_002FF0F0((sound << 8) | bank);
                break;
            }
        } else if (sound == (slot & 0x7FFF)) {
            s32 time = op[3];

            if (time == 0) {
                time = 0xFFFF;
            }
            func_002FF500((sound << 8) | bank, time);
            break;
        }
    }
    D_0048FD40.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F7480);
#endif

s32 func_002F7570(void) {
    func_002FF220();
    func_002FF680();
    return 1;
}

s32 func_002F75A0(void) {
    func_002FF8B0();
    return 0x81;
}

s32 func_002F75C0(void) {
    func_002FF910();
    return 0x81;
}

s32 func_002F75E0(void) {
    s32 id = (u16)((D_0048FD40.code[D_0048FD40.pos + 1] << 8) | D_0048FD40.code[D_0048FD40.pos]);

    if (id != 0xFFFF && D_00492640.bit1 == 1) {
        if (func_002FE610() <= 0) {
            return 0x80;
        }
        func_002FE590((u16)(((id << 1) & 0xFF00) + (id & 0x7F)) + 0x0C000000);
        D_0049D6A8.unk00 = 0;
        D_0049D6A8.unk04 = 0;
    }
    D_0048FD40.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002F76B0(void) {
    u16 id;

    if (D_00493370.skipText) {
        D_0048FD40.pos += 2;
        return 1;
    }
    id = (D_0048FD40.code[D_0048FD40.pos + 1] << 8) | D_0048FD40.code[D_0048FD40.pos];
    if (D_00486650 & 0x800) {
        D_0048FD40.pos += 2;
        return 1;
    }
    if (id != 0xFFFF && D_00492640.bit1 == 1) {
        if (func_002FE610() <= 0) {
            return 0x80;
        }
        func_002FE590((u16)(((id << 1) & 0xFF00) + (id & 0x7F)) + 0x0C000000);
        D_0049D6A8.unk00 = 1;
        D_0049D6A8.unk04 = 0;
    }
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F76B0);
#endif

s32 func_002F77D0(void) {
    D_0049D6A8.unk00 = 1;
    D_0049D6A8.unk04 = 0;
    if (D_0049BD87 != 0) {
        return 0x80;
    }
    return func_002FF960() != 0 ? 0x80 : 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F7830);

s32 func_002F79D0(void) {
    func_002FE590((u16)(D_0048FD40.code[D_0048FD40.pos] + (D_0048FD40.code[D_0048FD40.pos + 1] << 8)) + 0x0F000000);
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_002F7A30(void) {
    return D_0049BD87 != 0 ? 0x80 : 1;
}

s32 func_002F7A50(void) {
    func_002FE590(0x07000000);
    return 1;
}

#ifdef NON_MATCHING
s32 func_002F7A70(void) {
    func_002FF750(((u16)((D_0048FD40.code[D_0048FD40.pos + 1] << 8) | D_0048FD40.code[D_0048FD40.pos]) << 8) |
                      D_0048FD40.code[D_0048FD40.pos + 2],
                  0x3C, D_0048FD40.code[D_0048FD40.pos + 3], D_0048FD40.code[D_0048FD40.pos + 4],
                  D_0048FD40.code[D_0048FD40.pos + 5],
                  (D_0048FD40.code[D_0048FD40.pos + 7] << 8) | D_0048FD40.code[D_0048FD40.pos + 6]);
    D_0048FD40.pos += 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F7A70);
#endif

#ifdef NON_MATCHING
/* Plays sound op[2..3] of bank op[4] at the position op[5..10] (signed), volume op[11]. */
s32 func_002F7B00(void) {
    f32 pos[4];
    u32 sound = D_0048FD40.code[2] | (D_0048FD40.code[3] << 8);
    s32 x = (s16)(D_0048FD40.code[5] | (D_0048FD40.code[6] << 8));
    s32 y = (s16)(D_0048FD40.code[7] | (D_0048FD40.code[8] << 8));
    s32 z = (s16)(D_0048FD40.code[9] | (D_0048FD40.code[10] << 8));
    u32 volume = D_0048FD40.code[11];

    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1.0f;
    D_0048FD40.pos = 12;
    func_00303D40((sound << 8) | D_0048FD40.code[4], pos, 0, volume / 128.0f);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F7B00);
#endif

#ifdef NON_MATCHING
s32 func_002F7C10(void) {
    f32 pos[4];
    u32 sound = D_0048FD40.code[2] | (D_0048FD40.code[3] << 8);
    s32 x = (s16)(D_0048FD40.code[5] | (D_0048FD40.code[6] << 8));
    s32 y = (s16)(D_0048FD40.code[7] | (D_0048FD40.code[8] << 8));
    s32 z = (s16)(D_0048FD40.code[9] | (D_0048FD40.code[10] << 8));
    u32 near = D_0048FD40.code[13] | (D_0048FD40.code[14] << 8);
    u32 far = D_0048FD40.code[15] | (D_0048FD40.code[16] << 8);

    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    D_0048FD40.pos = 17;
    pos[3] = 1.0f;
    func_00303B00((sound << 8) | D_0048FD40.code[4], pos, D_0048FD40.code[11], D_0048FD40.code[12], (s32)near,
                  (s32)far);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F7C10);
#endif

s32 func_002F7D10(void) {
    u32 sound = D_0048FD40.code[3] << 8;
    sound = D_0048FD40.code[2] | sound;
    sound = (sound << 8) | D_0048FD40.code[4];

    D_0048FD40.pos = 5;
    func_00303C40(sound);
    return 1;
}

#ifdef NON_MATCHING
/* Plays the sound on channel op[1] (bank op[0]) at volume op[2]. */
s32 func_002F7D60(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 bank = op[0];
    u8 volume = op[2];
    u8 b = op[3];
    u8 a = op[4];
    u16 slot = D_0049C02A[op[1]];

    if (slot < 0x8000) {
        func_002FED90((slot << 8) | bank, volume);
    } else {
        func_002FF330(((slot & 0x7FFF) << 8) | bank, b, a, (u32)volume / 127.0f);
    }
    D_0048FD40.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F7D60);
#endif

#ifdef NON_MATCHING
/* Stops the sound on channel op[1] (bank op[0]; op[2]: the fade time, 0 none). */
s32 func_002F7E50(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 bank = op[0];
    u16 slot = D_0049C02A[op[1]];
    s32 time = op[2];

    if (slot < 0x8000) {
        func_002FF0F0((slot << 8) | bank);
    } else {
        if (time == 0) {
            time = 0xFFFF;
        }
        func_002FF500(((slot & 0x7FFF) << 8) | bank, time);
    }
    D_0048FD40.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F7E50);
#endif

#ifdef NON_MATCHING
/* Waits until the song D_0049BF46 is one of a 0xFF-terminated list. */
s32 func_002F7F00(void) {
    s32 wait = 1;
    s32 i;

    for (i = 0; D_0048FD40.code[D_0048FD40.pos + i] != 0xFF; i++) {
        if (D_0049BF46 == D_0048FD40.code[D_0048FD40.pos + i]) {
            wait = 0;
        }
    }
    if (wait) {
        return 0x80;
    }
    D_0048FD40.pos += i + 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F7F00);
#endif

#ifdef NON_MATCHING
/* Waits until the song D_0049BF34 points to is one of a 0xFF-terminated list. */
s32 func_002F7F90(void) {
    s32 wait = 1;
    s32 i;

    for (i = 0; D_0048FD40.code[D_0048FD40.pos + i] != 0xFF; i++) {
        if (D_0049BF34->unk0E == D_0048FD40.code[D_0048FD40.pos + i]) {
            wait = 0;
        }
    }
    if (wait) {
        return 0x80;
    }
    D_0048FD40.pos += i + 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F7F90);
#endif

#ifdef NON_MATCHING
s32 func_002F8020(void) {
    s8 code = D_0048FD40.code[D_0048FD40.pos];
    s32 channel = code & 0x7F;

    func_002FF500(((D_0049C02A[channel] << 8) | 0xFF) & 0x7FFFFF, 0xFFFF);
    func_002FE830(channel);
    D_0048FD40.pos += 1;
    return 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F8020);
#endif

#ifdef NON_MATCHING
s32 func_002F80B0(void) {
    u8 code = D_0048FD40.code[D_0048FD40.pos];
    s32 channel = code & 0x7F;
    s32 wait = code & 0x80;

    switch (D_0048FD40.step) {
    case 0:
        func_002FE590((u8)channel + 0x18000000);
        func_002FE590((D_00492640.bit0 << 8) + 0x15000000);
        D_0048FD40.step++;
    case 1:
        if ((wait ? 1 : 0) && D_0049BD87 != 0) {
            return 0x80;
        }
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F80B0);
#endif

#ifdef NON_MATCHING
s32 func_002F8190(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 b = op[2];
    u16 tempo = (op[1] << 8) | op[0];

    if (tempo > 0xEF1) {
        tempo = 0xEF1;
    }
    if (tempo < 0xF) {
        tempo = 0xF;
    }
    if (op[3] == 0) {
        func_002FE590((tempo << 8) + 0x12000000 + b);
    } else {
        func_002FE590((tempo << 8) + 0x16000000 + b);
    }
    D_0048FD40.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F8190);
#endif

s32 func_002F8250(void) {
    return 1;
}

s32 func_002F8260(void) {
    return 1;
}

s32 func_002F8270(void) {
    func_002FE590((D_00492640.bit0 << 8) + 0x15000000);
    return 1;
}

#ifdef NON_MATCHING
/* As func_002F6E00 without the check that the song already plays, with a shorter fade. */
s32 func_002F82B0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 song = op[1];
    u8 volume = op[2];
    u8 group = op[0];

    if (D_00493370.skipText) {
        D_0048FD40.pos += 4;
        return 1;
    }
    if ((group | 0x80) == 0xFF && song == 0xFF) {
        group = D_0049D6A8.songGroup;
        song = D_0049D6A8.song;
    }
    D_0048FF40 = (group << 8) | song;
    if (group < 0x80) {
        func_003187D0(group + 0x980);
    } else {
        func_003187D0((group & 0x7F) + 0x980);
    }
    if (func_002FE610() < 5) {
        return 0x80;
    }
    func_002FE590(0x06001E00);
    func_002FE590(0x07000000);
    if (group < 0x80) {
        func_002FE590((group << 8) + 0x02000000 + song);
        func_002FE590((group << 8) + 0x03000000 + song);
    } else {
        func_002FE590((group << 8) + song);
        func_002FE590(song + 0x01000000);
    }
    func_002FE590(volume + 0x04000000);
    D_0048FD40.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F82B0);
#endif

s32 func_002F8440(void) {
    return jtbl_004160F0[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
/* Starts the battle song for the moment: group 0x30/0x31 with game flag 0x481, else 0x2E/0x2F
 * before turn 5 and 0x32/0x33 after, the odd one when the attacker's owner is not 0. The song
 * number is never set (the original's bug, docs/game-engine.md section 7): it is whatever the
 * register held. op[0] picks the start without (0) or with a volume command. */
s32 func_002F8470(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 song;
    u8 group;

    if (func_00318890(0x481)) {
        if (D_004FE0E0.attacker->info->owner != 0) {
            group = 0x31;
        } else {
            group = 0x30;
        }
    } else if (D_0048FF28 < 5) {
        if (D_004FE0E0.attacker->info->owner != 0) {
            group = 0x2F;
        } else {
            group = 0x2E;
        }
    } else if (D_004FE0E0.attacker->info->owner != 0) {
        group = 0x33;
    } else {
        group = 0x32;
    }
    if (func_002FDD20(group, song) == 0) {
        s32 g = group;

        if (func_002FE610() < 5) {
            return 0x80;
        }
        if (g < 0x80) {
            if (op[0] == 0) {
                func_002FE590((g << 8) + 0x02000000 + song);
            } else {
                func_002FE590((g << 8) + 0x03000000 + song);
                func_002FE590(0x0400003F);
            }
        } else if (op[0] != 0) {
            func_002FE590(song + 0x01000000);
            func_002FE590(0x0400003F);
        } else {
            func_002FE590((g << 8) + song);
        }
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F5850", func_002F8470);
#endif

s32 func_002F8620(void) {
    return jtbl_00416100[D_0048FD40.args[0]]();
}
