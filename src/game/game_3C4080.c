#include "common.h"

/* An address cut of the game code (0x3C4080-0x3D4F40), compiled as C++; the functions keep
 * their func_XXXXXXXX names, declared extern "C". Its data stays in assembly until the whole
 * unit is C: functions with data of their own (strings, jump tables, local array templates)
 * are matched one by one behind NON_MATCHING ("Working in a big unit"). */

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C4080);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C4230);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C45C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C52D0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C5680);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C5880);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C5980);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C5A80);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C6040);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C6690);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C6A80);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C6C40);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C6EB0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C6F30);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C7610);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C7A90);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C8560);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CA640);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CABC0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CB120);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CB3E0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CB8F0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CBEB0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CC4C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CC6A0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CD7E0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CDF50);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003CFEA0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D1660);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D2490);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D2CD0);

/* The memory card manager (0x3D3290-0x3D4F40): a queue of up to 32 card commands
 * (func_003D4D00), run one step per call by func_003D37F0. Each command handler is a small
 * state machine over D_0050A29C: issue the libmc call, then poll mcSync (func_003D33C0), and
 * return 2 when done, 1 to wait, -1 or -2 on an error. The save image at D_00509930 (0x908
 * bytes) and the 0x7940-byte buffer at D_0050A240 carry a 16-bit checksum header. */

/* The card state from 0x50A250, as func_003D3A90 addresses it: per-port card type, free
 * space and format words after the port and slot. The other words keep their own names. */
typedef struct UnkMcCard {
    /* 0x00 */ s32 port;
    /* 0x04 */ char pad04[0x2C];
    /* 0x30 */ s32 type[2];
    /* 0x38 */ s32 free[2];
    /* 0x40 */ s32 format[2];
} UnkMcCard;

/* A 16-bit sum of the data after it and its complement (func_003D4B80, func_003D4E10). */
typedef struct UnkSaveSum {
    /* 0x00 */ u16 sum;
    /* 0x02 */ u16 check;
} UnkSaveSum;

typedef struct UnkSaveEntry {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ char pad07;
    /* 0x08 */ u8 unk08;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u8 unk0A;
    /* 0x0B */ u8 unk0B[13];
    /* 0x18 */ u8 unk18;
    /* 0x19 */ char pad19[0x27];
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 unk41;
    /* 0x42 */ char pad42[6];
    /* 0x48 */ s64 unk48;
} UnkSaveEntry;

/* The save image written to the card's main file (0x908 bytes). */
typedef struct UnkSave {
    /* 0x000 */ UnkSaveSum sum;
    /* 0x004 */ char pad004[0x94];
    /* 0x098 */ UnkSaveEntry entries[27];
} UnkSave;

extern "C" {

s32 mcInit(s32 type);
s32 mcChangeThreadPriority(s32 level);
s32 mcOpen(s32 port, s32 slot, const char *name, s32 mode);
s32 mcClose(s32 fd);
s32 mcRead(s32 fd, void *buffer, s32 size);
s32 mcWrite(s32 fd, const void *buffer, s32 size);
s32 mcSync(s32 mode, s32 *cmd, s32 *result);
s32 mcGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *format);
s32 mcFormat(s32 port, s32 slot);
s32 mcDelete(s32 port, s32 slot, const char *name);
s32 mcUnformat(s32 port, s32 slot);
s32 sprintf(char *buf, const char *fmt, ...);

void *func_0014F4C0(u32 size, s32 arg1, s32 align);
void func_0014F610(void *p);
s32 func_002B1F70(const char *path, s32 arg1);

void func_003D3290(void);
void func_003D3340(void);
void func_003D3380(void);
s32 func_003D33C0(void);
void func_003D37F0(void);
s32 func_003D3A30(void);
s32 func_003D3A70(void);
s32 func_003D3A90(void);
s32 func_003D3B40(void);
s32 func_003D3BD0(void);
void func_003D4AC0(void);
s64 func_003D4B70(void);
void func_003D4B80(UnkSaveSum *sum, u16 *data, s32 size);
void func_003D4C70(void);
void func_003D4CA0(void);
void func_003D4CD0(void);
s32 func_003D4CF0(void);
s32 func_003D4D00(s32 cmd, s32 arg);
s32 func_003D4DA0(void);
void func_003D4DD0(void);
s32 func_003D4E10(UnkSaveSum *sum, u16 *data, s32 size);
void func_003D4F10(void);

extern u8 D_0048FF62;
extern u8 D_0048FF63;
extern u8 D_0048FF64;
extern u8 D_0048FF65;
extern s64 D_00493380;
extern UnkSave D_00509930;
extern void *D_0050A240;
extern UnkMcCard D_0050A250;
extern s32 D_0050A254;
extern s32 D_0050A258;
extern s32 D_0050A25C;
extern s32 D_0050A264;
extern s32 D_0050A268;
extern s32 D_0050A26C;
extern s32 D_0050A270;
extern s32 D_0050A274;
extern s32 D_0050A278;
extern s32 D_0050A27C;
extern s32 D_0050A280[2];
extern s32 D_0050A290[2];
extern s32 D_0050A298;
extern s32 D_0050A29C;
extern s32 D_0050A2A0;
extern s32 D_0050A2A4;
extern s32 D_0050A2A8[32];
extern s32 D_0050A328[32];

}

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3290);

/* Allocates the 0x7940-byte card buffer once. */
void func_003D3340(void) {
    if (D_0050A240 == NULL) {
        D_0050A240 = func_0014F4C0(0x7940, 1, 0x10);
    }
}

/* Frees the card buffer. */
void func_003D3380(void) {
    if (D_0050A240 != NULL) {
        if (D_0050A240 != NULL) {
            func_0014F610(D_0050A240);
        }
        D_0050A240 = NULL;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D33C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D37F0);

/* Command 0: select the port given as the command's argument. */
s32 func_003D3A30(void) {
    D_0050A250.port = D_0050A328[D_0050A2A4];
    D_0050A254 = 0;
    return 2;
}

/* Command 1: no port. */
#ifdef NON_MATCHING
s32 func_003D3A70(void) {
    D_0050A254 = 0;
    D_0050A250.port = -1;
    return 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3A70);
#endif

/* Command 2: read the card's type, free space and format. */
#ifdef NON_MATCHING
s32 func_003D3A90(void) {
    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        return mcGetInfo(D_0050A250.port, D_0050A254, &D_0050A250.type[D_0050A250.port],
                         &D_0050A250.free[D_0050A250.port], &D_0050A250.format[D_0050A250.port]) != 0
                   ? -2
                   : 1;
    case 1:
        return func_003D33C0();
    case 2:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3A90);
#endif

/* Formats the card. */
#ifdef NON_MATCHING
s32 func_003D3B40(void) {
    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        return mcFormat(D_0050A250.port, D_0050A254) != 0 ? -2 : 1;
    case 1:
        return func_003D33C0();
    case 2:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3B40);
#endif

/* Unformats the card, waiting for the result. */
#ifdef NON_MATCHING
s32 func_003D3BD0(void) {
    s32 result;

    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        result = mcUnformat(D_0050A250.port, D_0050A254);
        mcSync(0, NULL, &result);
        return result != 0 ? -2 : 1;
    case 1:
        return func_003D33C0();
    case 2:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3BD0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3C80);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3E00);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3FC0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4410);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4610);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4790);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D48A0);

INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D49B0);

/* Resets the 27 save entries and the save image's checksum. */
#ifdef NON_MATCHING
void func_003D4AC0(void) {
    s32 i;

    for (i = 0; i < 27; i++) {
        UnkSaveEntry *entry = &D_00509930.entries[i];

        entry->unk06 = 0;
        entry->unk00 = 0;
        entry->unk04 = 1;
        entry->unk08 = 0xFF;
        entry->unk09 = 1;
        entry->unk0A = 1;
        entry->unk0B[0] = 0;
        entry->unk0B[1] = 0;
        entry->unk0B[2] = 0;
        entry->unk0B[3] = 0;
        entry->unk0B[4] = 0;
        entry->unk0B[5] = 0;
        entry->unk0B[6] = 0;
        entry->unk0B[7] = 0;
        entry->unk0B[8] = 0;
        entry->unk0B[9] = 0;
        entry->unk0B[10] = 0;
        entry->unk0B[11] = 0;
        entry->unk0B[12] = 0;
        entry->unk18 = 0x1F;
        entry->unk40 = 0;
        entry->unk41 = 0;
        entry->unk48 = 0;
    }
    func_003D4B80(&D_00509930.sum, (u16 *)&D_00509930, sizeof(UnkSave));
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4AC0);
#endif

s64 func_003D4B70(void) {
    return D_00493380;
}

/* Writes the 16-bit sum of `size` bytes at `data`, and its complement. */
#ifdef NON_MATCHING
void func_003D4B80(UnkSaveSum *sum, u16 *data, s32 size) {
    u16 total;
    s32 i;

    sum->sum = 0;
    sum->check = 0xFFFF;
    total = 0;
    for (i = 0; i < size / 2; i++) {
        total += *data++;
    }
    sum->sum = total;
    sum->check = (s16)total ^ 0xFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4B80);
#endif

void func_003D4C70(void) {
    D_0048FF62 = 0;
    D_0048FF63 = 0;
    D_0048FF64 = 0;
    D_0048FF65 = 0;
}

#ifdef NON_MATCHING
void func_003D4CA0(void) {
    if (D_0048FF62 < 2) {
        D_0048FF62 = 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4CA0);
#endif

#ifdef NON_MATCHING
void func_003D4CD0(void) {
    if (D_0048FF62 < 2) {
        D_0048FF62 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4CD0);
#endif

s32 func_003D4CF0(void) {
    return 1;
}

/* Queues card command `cmd` with its argument; 0 when the queue is full. */
#ifdef NON_MATCHING
s32 func_003D4D00(s32 cmd, s32 arg) {
    if (D_0050A298 >= 32) {
        return 0;
    }
    D_0050A2A8[D_0050A2A0] = cmd;
    D_0050A328[D_0050A2A0] = arg;
    D_0050A298++;
    D_0050A2A0++;
    if (D_0050A2A0 >= 32) {
        D_0050A2A0 = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4D00);
#endif

/* 1 when the queue is empty or the manager has stopped. */
s32 func_003D4DA0(void) {
    if (D_0050A298 == 0 || D_0050A258 == 1) {
        return 1;
    }
    return 0;
}

void func_003D4DD0(void) {
    func_003D4F10();
    D_0050A274 = 0;
    D_0050A278 = 0;
    D_0050A27C = 0;
}

/* 1 when the sum header matches the `size` bytes at `data`. */
#ifdef NON_MATCHING
s32 func_003D4E10(UnkSaveSum *sum, u16 *data, s32 size) {
    u16 total;
    s32 i;

    total = 0;
    for (i = 0; i < size / 2; i++) {
        total += *data++;
    }
    return sum->sum == total && sum->check == (total ^ 0xFFFF);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4E10);
#endif

void func_003D4F10(void) {
    D_0050A298 = 0;
    D_0050A29C = 0;
    D_0050A2A0 = 0;
    D_0050A2A4 = 0;
}
