#include "common.h"
#include "string.h"

/* An address cut of the game code (0x3C4080-0x3D4F40), compiled as C++; the functions keep
 * their func_XXXXXXXX names, declared extern "C". Its data stays in assembly until the whole
 * unit is C: functions with data of their own (strings, jump tables, local array templates)
 * are matched one by one behind NON_MATCHING ("Working in a big unit"). */

/* The capsule board (the object these functions take first): per-player counters at 0x80,
 * then the pieces from 0xFC0 with their count at 0x2FC0. */
typedef struct UnkPiece {
    /* 0x0 */ u8 owner;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 x;
    /* 0x3 */ u8 y;
    /* 0x4 */ u16 flags;
    /* 0x6 */ u16 unk6;
} UnkPiece;

typedef struct UnkBoard {
    /* 0x0000 */ char pad0000[0x80];
    /* 0x0080 */ u16 counts[32][53];
    /* 0x0DC0 */ char pad0DC0[0x200];
    /* 0x0FC0 */ UnkPiece pieces[1024];
    /* 0x2FC0 */ u16 pieceCount;
} UnkBoard;

extern "C" {

void func_003C1000(UnkBoard *board, s32 arg1, s32 arg2);

s32 func_003C4080(UnkBoard *board);
s32 func_003C6EB0(UnkBoard *board, u8 x, u8 y);

}

#ifdef NON_MATCHING
/* Clears counters 0x10-0x1D of every player that has no active piece with flags 1 and 4 (and
 * not 0x10) left on the board. */
s32 func_003C4080(UnkBoard *board) {
    s32 player;
    s32 i;
    s32 k;

    func_003C1000(board, 0x10, 5);
    func_003C1000(board, 0x12, 6);
    func_003C1000(board, 0x15, 4);
    func_003C1000(board, 0x16, 4);
    func_003C1000(board, 0x17, 4);
    func_003C1000(board, 0x19, 4);
    func_003C1000(board, 0x1A, 4);
    func_003C1000(board, 0x1B, 4);
    func_003C1000(board, 0x1C, 4);
    func_003C1000(board, 0x1D, 4);
    for (player = 0; player < 32; player++) {
        for (i = 0; i < board->pieceCount; i++) {
            UnkPiece *piece = &board->pieces[i];

            if ((piece->flags & 1) && (piece->flags & 4) && !(piece->flags & 0x10) &&
                piece->owner == player) {
                break;
            }
        }
        if (i == board->pieceCount) {
            for (k = 0x10; k < 0x1E; k++) {
                board->counts[player][k] = 0;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C4080);
#endif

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

/* The colour of board square (x, y), x 1-9 and y 4-13, as 1 or -1 in a checkerboard; 0 off the
 * board. */
#ifdef NON_MATCHING
s32 func_003C6EB0(UnkBoard *board, u8 x, u8 y) {
    if (x <= 0 || x >= 10 || y < 4 || y >= 14) {
        return 0;
    }
    if ((u8)(x - 1) & 1) {
        return ((u8)(y - 4) & 1) ? 1 : -1;
    }
    return ((u8)(y - 4) & 1) ? -1 : 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003C6EB0);
#endif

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

typedef struct UnkCardRecord {
    /* 0x0000 */ char pad0000[0x153];
    /* 0x0153 */ u8 unk153;
    /* 0x0154 */ char pad0154[0x2714];
} UnkCardRecord;

/* A card file of three records (/BASLUS-20940/file<n>, record n % 3), read into the 0x7940-byte
 * buffer D_0050A240. */
typedef struct UnkCardFile {
    /* 0x0000 */ UnkSaveSum sum;
    /* 0x0004 */ UnkCardRecord records[3];
    /* 0x793C */ char pad793C[4];
} UnkCardFile;

extern "C" {

s32 mcInit(void);
s32 mcChangeThreadPriority(s32 level);
s32 mcOpen(s32 port, s32 slot, const char *name, s32 mode);
s32 mcClose(s32 fd);
s32 mcRead(s32 fd, void *buffer, s32 size);
s32 mcWrite(s32 fd, const void *buffer, s32 size);
s32 mcSync(s32 mode, s32 *cmd, s32 *result);
s32 mcGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *format);
s32 mcFormat(s32 port, s32 slot);
s32 mcMkDir(s32 port, s32 slot, const char *name);
s32 mcDelete(s32 port, s32 slot, const char *name);
s32 mcUnformat(s32 port, s32 slot);
int sprintf(char *buf, const char *fmt, ...);

void *func_0014F4C0(u32 size, s32 arg1, s32 align);
void func_0014F610(void *p);
s32 func_002B1F70(const char *path, const char *args);
u8 *func_002B1EA0(s32 index);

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
s32 func_003D3C80(void);
s32 func_003D3E00(void);
s32 func_003D3FC0(void);
s32 func_003D4410(void);
s32 func_003D4610(void);
s32 func_003D4790(void);
s32 func_003D48A0(void);
s32 func_003D49B0(void);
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
extern u16 D_00509932;
extern UnkCardFile *D_0050A240;
extern char D_0050A3C3[];
extern void *D_0050A404;
extern s32 D_0050A408;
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
extern s32 (*D_00424E60[])(void);
extern s32 D_00424E10[16];
extern char *D_00424E50[3];
extern char D_0050A480[];
extern u16 D_0050A486;
extern s32 D_0050A48C;
extern s32 D_0050A490[16];
extern f32 D_0050A4D0[12];
extern f32 D_0050A500[12];
extern f32 D_0050A530[4];
extern char D_0050A540[];
extern char D_0050A584[];
extern char D_0050A5C4[];
extern char D_0050A604[];
extern f32 D_0050A410[12];
extern f32 D_0050A440[12];
extern f32 D_0050A470[4];
extern s32 D_0050A8D0;
extern u8 *D_0050A8D8;

}

#ifdef NON_MATCHING
/* Loads the card modules (func_002B1F70 retries SifLoadModule), starts libmc and resets the
 * manager. */
void func_003D3290(void) {
    func_002B1F70("cdrom0:\\IRX\\MCMAN.IRX;1", NULL);
    func_002B1F70("cdrom0:\\IRX\\MCSERV.IRX;1", NULL);
    mcInit();
    mcChangeThreadPriority(100);
    mcSync(0, NULL, &D_0050A268);
    D_0050A240 = NULL;
    D_0050A26C = -1;
    D_0050A250.port = -1;
    D_0050A258 = 0;
    D_0050A25C = 0;
    D_0050A274 = 0;
    D_0050A270 = 0;
    D_0050A278 = 0;
    D_0050A27C = 0;
    func_003D4F10();
    func_003D4C70();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3290);
#endif

/* Allocates the 0x7940-byte card buffer once. */
void func_003D3340(void) {
    if (D_0050A240 == NULL) {
        D_0050A240 = (UnkCardFile *)func_0014F4C0(sizeof(UnkCardFile), 1, 0x10);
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

#ifdef NON_MATCHING
/* Polls the running libmc call: 0 while it runs, 1 when none was started; when it has
 * finished, turns its result into an error code in D_0050A274 (or keeps the opened file in
 * D_0050A26C) and returns -1 on an error, 1 otherwise. */
s32 func_003D33C0(void) {
    s32 done = mcSync(1, &D_0050A264, &D_0050A268);

    if (done == 0) {
        return 0;
    }
    if (done == -1) {
        return 1;
    }
    switch (D_0050A264) {
    case 1:
        if (D_0050A280[D_0050A250.port] == 0 || D_0050A268 < -10) {
            D_0050A274 = 10;
        } else if (D_0050A280[D_0050A250.port] != 2) {
            D_0050A274 = 9;
        } else if (D_0050A268 == -1) {
            D_0050A274 = 1;
        } else if (D_0050A290[D_0050A250.port] == 0 || D_0050A268 == -2) {
            D_0050A274 = 7;
        }
        break;
    case 16:
    case 17:
        if (D_0050A268 != 0) {
            D_0050A274 = 12;
        }
        break;
    case 13:
        if (D_0050A268 < -10) {
            D_0050A274 = 10;
        } else if (D_0050A268 == -4 || D_0050A268 == 0) {
            D_0050A274 = 6;
        } else if (D_0050A268 == -2) {
            D_0050A274 = 7;
        }
        break;
    case 11:
        if (D_0050A268 < -10) {
            D_0050A274 = 10;
        } else if (D_0050A268 == -3) {
            D_0050A274 = 8;
        } else if (D_0050A268 == -2) {
            D_0050A274 = 7;
        }
        break;
    case 2:
        if (D_0050A268 >= 0) {
            D_0050A26C = D_0050A268;
        } else if (D_0050A268 < -10) {
            D_0050A274 = 10;
        } else if (D_0050A268 == -4) {
            D_0050A274 = 6;
        } else if (D_0050A268 == -3) {
            D_0050A274 = 8;
        } else if (D_0050A268 == -2) {
            D_0050A274 = 7;
        }
        break;
    case 3:
        if (D_0050A268 == 0) {
            D_0050A26C = -1;
        } else if (D_0050A268 < -10) {
            D_0050A274 = 10;
        } else if (D_0050A268 == -4) {
            D_0050A274 = 6;
        } else if (D_0050A268 == -2) {
            D_0050A274 = 7;
        }
        break;
    case 6:
        if (D_0050A268 < -10) {
            D_0050A274 = 10;
        } else if (D_0050A268 == -8) {
            D_0050A274 = 3;
        } else if (D_0050A268 == -4) {
            D_0050A274 = 6;
        } else if (D_0050A268 == -3) {
            D_0050A274 = 8;
        } else if (D_0050A268 == -2) {
            D_0050A274 = 7;
        }
        break;
    case 5:
        if (D_0050A268 < -10) {
            D_0050A274 = 10;
        } else if (D_0050A268 == -4) {
            D_0050A274 = 6;
        } else if (D_0050A268 == -3) {
            D_0050A274 = 5;
        } else if (D_0050A268 == -2) {
            D_0050A274 = 7;
        }
        break;
    case 15:
        if (D_0050A268 < -10) {
            D_0050A274 = 10;
        } else if (D_0050A268 == -4) {
            D_0050A274 = 6;
        } else if (D_0050A268 == -5) {
            D_0050A274 = 6;
        } else if (D_0050A268 == -2) {
            D_0050A274 = 7;
        }
        break;
    case 0:
    case 4:
    case 7:
    case 8:
    case 20:
        break;
    }
    return D_0050A274 == 0 ? 1 : -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D33C0);
#endif

/* Runs one step of the command at the head of the queue (D_00424E60 holds the handlers):
 * 2 pops it, 1 advances its step, -2 retries up to 60 times (then error 11), -1 stops the
 * manager (error 10 retries up to 7 times) and closes an open file. With the queue empty it
 * queues a card check (command 2) while a port is selected. */
#ifdef NON_MATCHING
void func_003D37F0(void) {
    s32 result;

    switch (D_0050A258) {
    case 0:
        if (D_0050A298 == 0) {
            if (D_0050A250.port >= 0) {
                func_003D4D00(2, 0);
            }
            break;
        }
        if (D_0050A29C == 0) {
            result = mcSync(1, &D_0050A264, &D_0050A268);
            if (result == 0) {
                break;
            }
        }
        switch (D_00424E60[D_0050A2A8[D_0050A2A4]]()) {
        case 2:
            D_0050A298--;
            D_0050A2A4++;
            if (D_0050A2A4 >= 32) {
                D_0050A2A4 = 0;
            }
            D_0050A29C = 0;
            break;
        case 1:
            D_0050A29C++;
            break;
        case 0:
            break;
        case -2:
            if (D_0050A278 < 60) {
                D_0050A278++;
                D_0050A29C = 0;
                break;
            }
            D_0050A274 = 11;
            /* fall through */
        case -1:
            if (D_0050A274 == 10 && D_0050A27C < 7) {
                D_0050A27C++;
                D_0050A29C = 0;
                D_0050A274 = 0;
                break;
            }
            func_003D4F10();
            D_0050A258++;
            if (D_0050A26C >= 0) {
                mcClose(D_0050A26C);
                mcSync(0, NULL, &result);
            }
            break;
        }
        break;
    case 1:
        if (D_0050A274 == 0) {
            D_0050A258--;
        }
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D37F0);
#endif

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

#ifdef NON_MATCHING
/* Command 5: writes the save image to /BASLUS-20940/BASLUS-20940. */
s32 func_003D3C80(void) {
    char path[64] = {0};
    s32 len;

    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        len = strlen("/BASLUS-20940");
        strcpy(path, "/BASLUS-20940/");
        strcpy(path + len + 1, "BASLUS-20940");
        return mcOpen(D_0050A250.port, D_0050A254, path, 0x203) != 0 ? -2 : 1;
    case 1:
        return func_003D33C0();
    case 2:
        return mcWrite(D_0050A26C, &D_00509930, sizeof(UnkSave)) != 0 ? -2 : 1;
    case 3:
        return func_003D33C0();
    case 4:
        return mcClose(D_0050A26C) != 0 ? -2 : 1;
    case 5:
        return func_003D33C0();
    case 6:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3C80);
#endif

#ifdef NON_MATCHING
/* Command 6: reads the save image back and checks its sum (error 2 when it is wrong). */
s32 func_003D3E00(void) {
    char path[64] = {0};
    s32 len;

    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        len = strlen("/BASLUS-20940");
        strcpy(path, "/BASLUS-20940/");
        strcpy(path + len + 1, "BASLUS-20940");
        return mcOpen(D_0050A250.port, D_0050A254, path, 3) != 0 ? -2 : 1;
    case 1:
        return func_003D33C0();
    case 2:
        D_00509930.sum.sum = 0x9999;
        D_00509932 = 0x9999;
        return mcRead(D_0050A26C, &D_00509930, sizeof(UnkSave)) != 0 ? -2 : 1;
    case 3:
        return func_003D33C0();
    case 4:
        return mcClose(D_0050A26C) != 0 ? -2 : 1;
    case 5:
        return func_003D33C0();
    case 6:
        if (!func_003D4E10(&D_00509930.sum, (u16 *)&D_00509930, sizeof(UnkSave))) {
            D_0050A274 = 2;
            return -1;
        }
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3E00);
#endif

#ifdef NON_MATCHING
/* Command 7: creates /BASLUS-20940, writes icon.sys (the sceMcIconSys at D_0050A480, title
 * "ＹｕＧｉＯｈ！ＣＡＰＳＵＬＥＭＯＮＳＴＥＲ　ＣＯＬＩＳＥＵＭ" in Shift-JIS), then the three icon files
 * named at D_00424E50 from the pack func_002B1EA0 returns: each pack entry holds a word
 * offset to its data and the next entry's offset ends it. */
s32 func_003D3FC0(void) {
    char path[64] = {0};
    s32 len;
    u8 *p;
    u32 start;

    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        D_0050A8D0 = 0;
        D_0050A8D8 = func_002B1EA0(D_0050A328[D_0050A2A4]);
        return mcMkDir(D_0050A250.port, D_0050A254, "/BASLUS-20940") != 0 ? -2 : 1;
    case 1:
        return func_003D33C0();
    case 2:
        strcpy(path, "/BASLUS-20940/icon.sys");
        return mcOpen(D_0050A250.port, D_0050A254, path, 0x203) != 0 ? -2 : 1;
    case 3:
        return func_003D33C0();
    case 4:
        memset(D_0050A480, 0, 0x3C4);
        strcpy(D_0050A480, "PS2D");
        strcpy(D_0050A540, "\x82\x78\x82\x95\x82\x66\x82\x89\x82\x6E\x82\x88\x81\x49\x82\x62\x82\x60"
                           "\x82\x6F\x82\x72\x82\x74\x82\x6B\x82\x64\x82\x6C\x82\x6E\x82\x6D\x82\x72"
                           "\x82\x73\x82\x64\x82\x71\x81\x40\x82\x62\x82\x6E\x82\x6B\x82\x68\x82\x72"
                           "\x82\x64\x82\x74\x82\x6C");
        D_0050A486 = 0x1C;
        D_0050A48C = 0x60;
        memcpy(D_0050A490, D_00424E10, sizeof(D_0050A490));
        memcpy(D_0050A4D0, D_0050A410, sizeof(D_0050A4D0));
        memcpy(D_0050A500, D_0050A440, sizeof(D_0050A500));
        memcpy(D_0050A530, D_0050A470, sizeof(D_0050A530));
        strcpy(D_0050A584, D_00424E50[0]);
        strcpy(D_0050A5C4, D_00424E50[1]);
        strcpy(D_0050A604, D_00424E50[2]);
        return mcWrite(D_0050A26C, D_0050A480, 0x3C4) != 0 ? -2 : 1;
    case 5:
        return func_003D33C0();
    case 6:
        return mcClose(D_0050A26C) != 0 ? -2 : 1;
    case 7:
        return func_003D33C0();
    case 8:
        len = strlen("/BASLUS-20940");
        strcpy(path, "/BASLUS-20940/");
        strcpy(path + len + 1, D_00424E50[D_0050A8D0]);
        return mcOpen(D_0050A250.port, D_0050A254, path, 0x203) != 0 ? -2 : 1;
    case 9:
        return func_003D33C0();
    case 10:
        p = D_0050A8D8;
        start = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
        return mcWrite(D_0050A26C, p + start,
                       (p[4] | (p[5] << 8) | (p[6] << 16) | (p[7] << 24)) - start + 4) != 0
                   ? -2
                   : 1;
    case 11:
        return func_003D33C0();
    case 12:
        return mcClose(D_0050A26C) != 0 ? -2 : 1;
    case 13:
        return func_003D33C0();
    case 14:
        if (++D_0050A8D0 < 3) {
            D_0050A29C -= 6;
            D_0050A8D8 += 4;
            return 0;
        }
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D3FC0);
#endif

#ifdef NON_MATCHING
/* Command 8: reads card file <arg / 3> into D_0050A240 and checks its sum (error 2). */
s32 func_003D4410(void) {
    char path[64] = {0};

    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        sprintf(path, "%s/file%d", "/BASLUS-20940", D_0050A328[D_0050A2A4] / 3);
        D_0050A240->sum.sum = 0x9999;
        D_0050A240->sum.check = 0x9999;
        D_0050A240->records[0].unk153 = 0xFF;
        D_0050A240->records[1].unk153 = 0xFF;
        D_0050A240->records[2].unk153 = 0xFF;
        return mcOpen(D_0050A250.port, D_0050A254, path, 3) != 0 ? -2 : 1;
    case 1:
        return func_003D33C0();
    case 2:
        return mcRead(D_0050A26C, D_0050A240, sizeof(UnkCardFile)) != 0 ? -2 : 1;
    case 3:
        return func_003D33C0();
    case 4:
        return mcClose(D_0050A26C) != 0 ? -2 : 1;
    case 5:
        return func_003D33C0();
    case 6:
        if (!func_003D4E10(&D_0050A240->sum, (u16 *)D_0050A240, sizeof(UnkCardFile))) {
            D_0050A274 = 2;
            return -1;
        }
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4410);
#endif

#ifdef NON_MATCHING
/* Command 9: writes D_0050A240 to card file <arg / 3>. */
s32 func_003D4610(void) {
    char path[64] = {0};

    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        sprintf(path, "%s/file%d", "/BASLUS-20940", D_0050A328[D_0050A2A4] / 3);
        return mcOpen(D_0050A250.port, D_0050A254, path, 0x203) != 0 ? -2 : 1;
    case 1:
        return func_003D33C0();
    case 2:
        return mcWrite(D_0050A26C, D_0050A240, sizeof(UnkCardFile)) != 0 ? -2 : 1;
    case 3:
        return func_003D33C0();
    case 4:
        return mcClose(D_0050A26C) != 0 ? -2 : 1;
    case 5:
        return func_003D33C0();
    case 6:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4610);
#endif

#ifdef NON_MATCHING
/* Command 10: reads D_0050A408 bytes of the file named at D_0050A3C3 into D_0050A404. */
s32 func_003D4790(void) {
    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        return mcOpen(D_0050A250.port, D_0050A254, D_0050A3C3, 3) != 0 ? -2 : 1;
    case 1:
        return func_003D33C0();
    case 2:
        return mcRead(D_0050A26C, D_0050A404, D_0050A408) != 0 ? -2 : 1;
    case 3:
        return func_003D33C0();
    case 4:
        return mcClose(D_0050A26C) != 0 ? -2 : 1;
    case 5:
        return func_003D33C0();
    case 6:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D4790);
#endif

#ifdef NON_MATCHING
/* Command 11: writes D_0050A408 bytes at D_0050A404 to the file named at D_0050A3C3. */
s32 func_003D48A0(void) {
    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        return mcOpen(D_0050A250.port, D_0050A254, D_0050A3C3, 0x203) != 0 ? -2 : 1;
    case 1:
        return func_003D33C0();
    case 2:
        return mcWrite(D_0050A26C, D_0050A404, D_0050A408) != 0 ? -2 : 1;
    case 3:
        return func_003D33C0();
    case 4:
        return mcClose(D_0050A26C) != 0 ? -2 : 1;
    case 5:
        return func_003D33C0();
    case 6:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D48A0);
#endif

#ifdef NON_MATCHING
/* Command 12: deletes card file <arg / 3>. */
s32 func_003D49B0(void) {
    char path[64] = {0};

    switch (D_0050A29C) {
    case 0:
        if (D_0050A250.port < 0) {
            return 2;
        }
        sprintf(path, "%s/file%d", "/BASLUS-20940", D_0050A328[D_0050A2A4] / 3);
        return mcDelete(D_0050A250.port, D_0050A254, path) != 0 ? -2 : 1;
    case 1:
        return func_003D33C0();
    case 2:
        return 2;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C4080", func_003D49B0);
#endif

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
