#include "common.h"
#include "game/scriptstate.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/stage.h"

/* Event-script opcode handlers (docs/game-engine.md, "Event scripts") and the script threads:
 * D_00493880 holds up to 255 saved interpreter states, one per script window.
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* The part of a stage entry's track these opcodes use. */
class UnkEntryTrack {
public:
    /* 0x00 */ char pad00[0x9C];
    /* 0x9C */ f32 unk9C;
};

/* A saved interpreter state, its variables and flags. */
typedef struct UnkScriptThread {
    /* 0x000 */ u8 *code;
    /* 0x004 */ char pad004[0x48];
    /* 0x04C */ u16 depth;
    /* 0x04E */ u16 unk4E;
    /* 0x050 */ char pad050[4];
    /* 0x054 */ f32 timer2;
    /* 0x058 */ char pad058[4];
    /* 0x05C */ s32 pos;
    /* 0x060 */ u8 op;
    /* 0x061 */ char pad061[0xF];
    /* 0x070 */ u8 unk70;
    /* 0x071 */ u8 unk71;
    /* 0x072 */ char pad072[0x22];
    /* 0x094 */ s32 unk94;
    /* 0x098 */ u8 owner;
    /* 0x099 */ char pad099[3];
    /* 0x09C */ u8 *start;
    /* 0x0A0 */ s32 vars[44];
    /* 0x150 */ s32 *curVars;
    /* 0x154 */ char pad154[4];
    /* 0x158 */ u32 flags;
} UnkScriptThread;

/* The script threads (D_00493880, 0x40C bytes): the current one at 0x3FC, the last created at
 * 0x404. Window numbers 0xFE and 0xFF stand for those two. */
typedef struct UnkScriptThreads {
    /* 0x000 */ UnkScriptThread *items[255];
    /* 0x3FC */ s32 cur;
    /* 0x400 */ char pad400[4];
    /* 0x404 */ s32 last;
} UnkScriptThreads;

/* The object at D_005033A0 (view): a table of stage records and the current index. */
typedef struct UnkStageTable {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ u8 *items[8];
    /* 0x24 */ s32 cur;
} UnkStageTable;

extern "C" {

extern UnkStageTable *D_005033A0;
void func_0033B490(UnkStageEntry *entry, u8 *color, u16 time, u32 mode);
void func_0033B010(UnkStageEntry *entry, u8 *color, u16 time, u32 mode);

extern s32 (*jtbl_004158D8[])(void);
/* The scripts' file: a table of offsets from its own start. */
extern s32 D_0044D070[];
extern s32 *D_00415178;
extern UnkScriptThreads *D_00493880;
extern char D_00493890[];
extern char D_0049A890[];
extern u8 D_004934EF;
extern u8 D_004934F0;
extern u8 D_0050323B;

void *func_0014F420(u32 size);
void func_0014F610(void *p);
void func_0014F780(void *p);
void *memset(void *p, s32 value, u32 size);
s32 func_0032E310(s32 code, s32 start);
s32 func_0032E090(s32 code, s32 start);
s32 func_0032F510(UnkEntryTrack *track);
void func_0033AFB0(UnkStageEntry *entry);
void func_00396940(UnkActor *actor);
void func_003187D0(u16 flag);
void func_00318810(u16 flag);
s32 func_00318890(u16 flag);
void func_0038D180(UnkActor *actor, s32 id, s32 c);
s32 func_00393950(UnkActor *actor, s32 id);
void func_002DDF90(s32 which);
void func_002DE860(void);
s32 func_002DF330(UnkScriptThreads *threads, s32 owner);
s32 func_002DF3A0(UnkScriptThreads *threads, s32 i);
s32 func_003937C0(UnkActor *actor, s32 id);
void func_00377D50(UnkActor *actor, s32 slot, void *clip);
void func_002DE600(s32 mode);
s32 func_002DE550(s32 n);
s32 func_002DE5B0(s32 n, s32 base);
void func_002DE720(s32 n);
s32 func_002DE7A0(u8 slot, s32 size);
void func_002DEDC0(UnkScriptThreads *threads, s32 i);
void func_002DF200(UnkScriptThreads *threads, s32 i, s32 value);
s32 func_002DF250(UnkScriptThreads *threads, s32 i, s32 value);
void func_002DF2B0(UnkScriptThreads *threads, s32 i, u8 owner);
u8 func_002DF2F0(UnkScriptThreads *threads, s32 i);
s32 func_002DF430(UnkScriptThreads *threads, s32 i, s32 end);
s32 func_002D9980(void); s32 func_002D9B10(void); s32 func_002DA1B0(void); s32 func_002DA2D0(void);
s32 func_002DA3C0(void); s32 func_002DA450(void); s32 func_002DA8E0(void); s32 func_002DAB00(void);
s32 func_002DADA0(void); s32 func_002DAF30(void); s32 func_002DB0F0(void); s32 func_002DB680(void);
s32 func_002DB920(void); s32 func_002DB9F0(void); s32 func_002DBAB0(void); s32 func_002DBB00(void);
s32 func_002DBCD0(void); s32 func_002DBD90(void); s32 func_002DC0A0(void); s32 func_002DC2C0(void);
s32 func_002DC490(void); s32 func_002DC550(void); s32 func_002DC660(void); s32 func_002DC920(void);
s32 func_002DCB40(void); s32 func_002DCDD0(void); s32 func_002DCF00(void); s32 func_002DD020(void);
s32 func_002DD1C0(void); s32 func_002DD3E0(void); s32 func_002DD470(void); s32 func_002DD550(void);
s32 func_002DD660(void); s32 func_002DDAA0(void); s32 func_002DDAD0(void); s32 func_002DDCF0(void);
s32 func_002DDF10(void); s32 func_002DE070(void); 
s32 func_002DE910(void);
s32 func_002DEC90(void); s32 func_002DEE10(void); 

s32 func_002DF480(void); s32 func_002DF490(void); s32 func_002DF4E0(void); s32 func_002DF540(void);
s32 func_002DF600(void); s32 func_002DF670(void); s32 func_002DF6A0(void); s32 func_002DF8E0(void);

}

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002D9980);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002D9B10);

#ifdef NON_MATCHING
/* Stores the cursor in the player's stat op[0]. */
s32 func_002DA1B0(void) {
    u8 player = D_0048FF30;
    u8 code = D_0048FD40.code[D_0048FD40.pos];
    s8 value = D_004FDFD0->cursor->sindex;

    if (code == 0) {
        D_0048FDE0.players[player].unk13 = value;
        D_0050323B = value;
    } else if (code == 1) {
        D_0048FDE0.players[player].unk11 = value;
        D_0050323B = value + 10;
    } else if (code == 2) {
        D_0048FDE0.players[player].unk12 = value;
        D_0050323B = value + 20;
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DA1B0);
#endif

/* Sets the cursor to the player's stat op[0]. */
s32 func_002DA2D0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 player = D_0048FF30;
    UnkBattleCursor *cursor = D_004FDFD0->cursor;

    D_0048FD40.regs[0] = 1;
    if (op[0] == 0) {
        cursor->value = D_0048FDE0.players[player].unk13;
    } else if (op[0] == 1) {
        cursor->value = D_0048FDE0.players[player].unk11;
    } else {
        cursor->value = D_0048FDE0.players[player].unk12;
    }
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_002DA3C0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 player = D_0048FF30;

    D_0048FD40.regs[0] = 1;
    D_0048FD40.regs[1] = 0x180;
    D_0048FD40.regs[1] = op[1] + (D_0048FDE0.players[player].unk13 * 8 + 0x400);
    D_0048FD40.regs[2] = player;
    D_0048FD40.pos += 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DA450);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DA8E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DAB00);

#ifdef NON_MATCHING
s32 func_002DADA0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 i = op[0];
    s32 id = (u16)((op[3] << 8) | op[2]);
    UnkActor *actor = &D_004FEA30[i];

    actor->info->owner = i / 16;
    D_0048FD40.regs[0] = op[1];
    if (i == 0 || i == 0x10) {
        D_0048FD40.regs[1] = func_003937C0(actor, id);
        D_0048FDE0.cards[(u8)i].flags = 1;
        D_0048FDE0.cards[(u8)i].id = 0x115;
    } else {
        D_0048FD40.regs[1] = func_00393950(actor, id);
        D_0048FDE0.cards[(u8)i].flags = 1;
        D_0048FDE0.cards[(u8)i].id = id;
    }
    D_0050323B = i;
    D_0048FD40.regs[2] = D_0048FF30;
    D_0048FD40.regs[3] = (u8)i;
    D_0048FD40.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DADA0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DAF30);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DB0F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DB680);

/* Waits until the track of actor op[0] ends or the timer passes op[1..2]. */
s32 func_002DB920(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkActor *actor = &D_004FEA30[(u8)func_0032E310(op[0], 0)];
    s16 time = (op[2] << 8) | op[1];

    if (func_0032F510(D_004869B0->entries[actor->entry]->track) != 0 || D_0048FD40.timer >= time) {
        D_0048FD40.pos += 3;
        return 1;
    }
    return 0x80;
}

s32 func_002DB9F0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkActor *actor = &D_004FEA30[func_0032E310(op[0], 0)];
    UnkEntryTrack *track = D_004869B0->entries[actor->entry]->track;

    if (track != NULL) {
        track->unk9C = (s16)((op[2] << 8) | op[1]);
    }
    D_0048FD40.pos += 3;
    return 1;
}

s32 func_002DBAB0(void) {
    u8 player = D_0048FF30;

    D_0048FD40.regs[0] = 1;
    D_0048FD40.regs[1] = D_0048FDE0.players[player].unk13 + 0x190;
    D_0048FD40.regs[2] = player;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DBB00);

/* Jumps to op[1..2] when actor op[0] has bit 3 set or is a leader (0 or 0x10). */
s32 func_002DBCD0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 i = func_0032E310(op[0], 0);
    UnkActor *actor = &D_004FEA30[i];

    if (actor->info->bits10.bit3 || i == 0 || i == 0x10) {
        D_0048FD40.pos = (s16)((op[2] << 8) | op[1]);
    }
    D_0048FD40.pos += 3;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DBD90);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DC0A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DC2C0);

#ifdef NON_MATCHING
s32 func_002DC490(void) {
    u8 i = 0;
    UnkActor *actor;

    if (D_0048FF30 != 0) {
        i += 0x10;
    }
    actor = &D_004FEA30[i];
    D_004934EF = actor->cur.pos.x / 10.0f;
    D_004934F0 = actor->cur.pos.z / 10.0f;
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DC490);
#endif

#ifdef NON_MATCHING
s32 func_002DC550(void) {
    u8 code = D_0048FD40.code[D_0048FD40.pos];
    s32 i;

    for (i = code == 0xFF ? 0 : func_0032E310(code, 0); i >= 0;) {
        UnkActor *actor = &D_004FEA30[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            func_00396940(actor);
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40 && code < 0x80) {
            i = func_0032E090(code - 0x40, i);
        } else {
            break;
        }
    }
    D_0048FD40.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DC550);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DC660);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DC920);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DCB40);

#ifdef NON_MATCHING
s32 func_002DCDD0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkActor *actor = &D_004FEA30[(u8)func_0032E310(op[0], 0)];
    u8 id = op[4];

    switch (op[3]) {
    case 0:
        id = actor->ids0[0];
        break;
    case 1:
        id = actor->ids1[id];
        break;
    case 2:
        id = actor->ids2[id];
        break;
    case 3:
        id = actor->ids3[id];
        break;
    case 4:
        id = actor->ids4[id];
        break;
    }
    func_00377D50(actor, op[1], &D_004869B0->clips[D_004869B0->entries[id]->clip]);
    D_0048FD40.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DCDD0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DCF00);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DD020);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DD1C0);

/* Sets (op[1] set) or clears flag 0x160 + actor. */
s32 func_002DD3E0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 i = func_0032E310(op[0], 0);

    if (op[1] != 0) {
        func_003187D0(i + 0x160);
    } else {
        func_00318810(i + 0x160);
    }
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_002DD470(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 i = func_0032E310(op[0], 0);

    if ((i == 0 && func_00318890(0x15C)) || (i == 0x10 && func_00318890(0x15D))) {
        D_0048FD40.pos += 1;
        D_0048FD40.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    } else {
        D_0048FD40.pos += 3;
        return 1;
    }
}

s32 func_002DD550(void) {
    UnkActor *actor;
    s32 i = (u8)func_0032E310(D_0048FD40.code[D_0048FD40.pos], 0);

    actor = &D_004FEA30[i];

    D_0048FD40.regs[0] = 1;
    func_0038D180(actor, D_0048FDE0.cards[i].id, 1);
    actor->info->bits10.bit3 = 1;
    D_0048FD40.regs[1] = func_00393950(actor, actor->info->id);
    D_0048FD40.regs[2] = actor->info->owner;
    D_0048FD40.regs[2] |= 0x80;
    D_0048FD40.regs[3] = i;
    D_0048FD40.pos += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DD660);

s32 func_002DDAA0(void) {
    return jtbl_004158D8[D_0048FD40.args[0]]();
}

#ifdef NON_MATCHING
/* Sets the tint of actor op[0]'s entry: to op[1..4] at once, then to op[5..8] over the time
 * op[9..10] with the mode op[11..14]. Colours are offset by the stage's and saturate. */
s32 func_002DDAD0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 from[4];
    u8 to[4];
    s32 i = func_0032E310(op[0], 0);
    u32 mode = (op[14] << 24) | (op[13] << 16) | (op[12] << 8) | op[11];
    UnkActor *actor = &D_004FEA30[i];
    u8 *stage = D_005033A0->items[D_005033A0->cur];
    u16 time = (op[10] << 8) | op[9];
    s32 sum;

    sum = op[1] + stage[0x1C];
    from[0] = sum >= 0x100 ? 0xFF : sum;
    sum = op[2] + stage[0x1D];
    from[1] = sum >= 0x100 ? 0xFF : sum;
    sum = op[3] + stage[0x1E];
    from[2] = sum >= 0x100 ? 0xFF : sum;
    from[3] = op[4];
    sum = op[5] + stage[0x1C];
    to[0] = sum >= 0x100 ? 0xFF : sum;
    sum = op[6] + stage[0x1D];
    to[1] = sum >= 0x100 ? 0xFF : sum;
    sum = op[7] + stage[0x1E];
    to[2] = sum >= 0x100 ? 0xFF : sum;
    to[3] = op[8];
    func_0033B490(D_004869B0->entries[actor->entry], from, 0, 0);
    func_0033B490(D_004869B0->entries[actor->entry], to, time, mode);
    D_0048FD40.pos += 15;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DDAD0);
#endif

#ifdef NON_MATCHING
/* Sets the tint of actor op[0]'s entry: to op[1..4] at once, then to op[5..8] over the time
 * op[9..10] with the mode op[11..14]. Colours are offset by the stage's and saturate. */
s32 func_002DDCF0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 from[4];
    u8 to[4];
    s32 i = func_0032E310(op[0], 0);
    u32 mode = (op[14] << 24) | (op[13] << 16) | (op[12] << 8) | op[11];
    UnkActor *actor = &D_004FEA30[i];
    u8 *stage = D_005033A0->items[D_005033A0->cur];
    u16 time = (op[10] << 8) | op[9];
    s32 sum;

    sum = op[1] + stage[8];
    from[0] = sum >= 0x100 ? 0xFF : sum;
    sum = op[2] + stage[9];
    from[1] = sum >= 0x100 ? 0xFF : sum;
    sum = op[3] + stage[0xA];
    from[2] = sum >= 0x100 ? 0xFF : sum;
    from[3] = op[4];
    sum = op[5] + stage[8];
    to[0] = sum >= 0x100 ? 0xFF : sum;
    sum = op[6] + stage[9];
    to[1] = sum >= 0x100 ? 0xFF : sum;
    sum = op[7] + stage[0xA];
    to[2] = sum >= 0x100 ? 0xFF : sum;
    to[3] = op[8];
    func_0033B010(D_004869B0->entries[actor->entry], from, 0, 0);
    func_0033B010(D_004869B0->entries[actor->entry], to, time, mode);
    D_0048FD40.pos += 15;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DDCF0);
#endif

s32 func_002DDF10(void) {
    UnkActor *actor = &D_004FEA30[func_0032E310(D_0048FD40.code[D_0048FD40.pos], 0)];

    func_0033AFB0(D_004869B0->entries[actor->entry]);
    D_0048FD40.pos += 1;
    return 1;
}

/* Starts script `which` of the file, with an empty call stack, and creates the thread table. */
void func_002DDF90(s32 which) {
    D_0048FD40.buf0 = D_00493890;
    D_0048FD40.buf1 = D_0049A890;
    D_0048FD40.code = (u8 *)D_0044D070 + D_0044D070[which & 3];
    D_0048FD40.pos = 0;
    D_0048FD40.timer2 = 0;
    D_0048FD40.depth = 0;
    D_0048FD40.op = 0xFF;
    D_0048FD40.unk4E = 0;
    D_0048FD40.unk70 = 0;
    D_0048FD40.unk71 = 0;
    if (D_00493880 == NULL) {
        UnkScriptThreads *threads = (UnkScriptThreads *)func_0014F420(0x40C);

        if (threads != NULL) {
            memset(threads, 0, 0x40C);
        }
        D_00493880 = threads;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DE070);

/* A jump table in the script: goes to the offset in entry n. */
s32 func_002DE550(s32 n) {
    u8 *entry = &D_0048FD40.code[D_0048FD40.pos] + n * 2;

    D_0048FD40.pos += (s16)((entry[1] << 8) | entry[0]);
    D_0048FD40.pos += n * 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002DE5B0(s32 n, s32 base) {
    s16 pos = base + n * 2;
    u8 *entry = D_0048FD40.code + pos;

    D_0048FD40.pos = pos + (s16)(entry[0] + (entry[1] << 8));
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DE5B0);
#endif

#ifdef NON_MATCHING
void func_002DE600(s32 mode) {
    s32 i;

    switch (mode) {
    case 0:
        memset(D_00415178, 0, 0xB0);
        D_004935B0 = D_00415178;
        break;
    case 1:
        D_004935B0 = D_00415178;
        for (i = 0; i < 4; i++) {
            func_002DE860();
            D_004935B0 += 11;
        }
        memset(D_00415178, 0, 0xB0);
        D_004935B0 = D_00415178;
        break;
    case 2:
        memset(D_004935B0, 0, 0x2C);
        break;
    case 3:
        func_002DE860();
        memset(D_004935B0, 0, 0x2C);
        break;
    case 4:
        func_002DE860();
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DE600);
#endif

#ifdef NON_MATCHING
/* Moves to the next (or previous) of the four variable blocks of D_00415178, wrapping around;
 * the value at 0x20 goes along. */
void func_002DE720(s32 n) {
    s32 *block = D_004935B0 + n * 11;
    s32 value = D_004935B0[8];

    if (block < D_00415178) {
        D_004935B0 = D_00415178 + 33;
    } else if (block >= D_00415178 + 44) {
        D_004935B0 = D_00415178;
    } else {
        D_004935B0 = block;
    }
    D_004935B0[8] = value;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DE720);
#endif

/* Allocates the block's buffer `slot`, freeing the one it had; bit `slot` of 0x28 marks it. */
s32 func_002DE7A0(u8 slot, s32 size) {
    s32 mask = 1 << slot;

    if (D_004935B0[10] & mask) {
        if (D_004935B0[slot] != 0) {
            func_0014F610((void *)D_004935B0[slot]);
        }
    }
    D_004935B0[10] |= mask;
    D_004935B0[slot] = (s32)func_0014F420(size);
    return D_004935B0[slot];
}

#ifdef NON_MATCHING
void func_002DE860(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 mask = 1 << i;

        if (D_004935B0[10] & mask) {
            if (D_004935B0[i] != 0) {
                func_0014F610((void *)D_004935B0[i]);
            }
            D_004935B0[10] &= ~mask;
            D_004935B0[i] = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DE860);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DE910);

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DEC90);

void func_002DEDC0(UnkScriptThreads *threads, s32 i) {
    if (i == 0xFE) {
        i = threads->last;
    } else if (i == 0xFF) {
        i = threads->cur;
    }
    if (threads->items[i] != NULL) {
        threads->items[i]->flags |= 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DEE10);

void func_002DF200(UnkScriptThreads *threads, s32 i, s32 value) {
    if ((u8)i == 0xFE) {
        i = (u8)threads->last;
    } else if ((u8)i == 0xFF) {
        i = (u8)threads->cur;
    }
    if (threads->items[(u8)i] != NULL) {
        threads->items[(u8)i]->unk94 = value;
    }
}

s32 func_002DF250(UnkScriptThreads *threads, s32 i, s32 value) {
    UnkScriptThread *thread;

    if ((u8)i == 0xFE) {
        i = (u8)threads->last;
    } else if ((u8)i == 0xFF) {
        i = (u8)threads->cur;
    }
    thread = threads->items[(u8)i];
    if (thread == NULL) {
        return 1;
    }
    return thread->unk94 >= value;
}

void func_002DF2B0(UnkScriptThreads *threads, s32 i, u8 owner) {
    if ((u8)i == 0xFE) {
        i = (u8)threads->last;
    } else if ((u8)i == 0xFF) {
        i = (u8)threads->cur;
    }
    threads->items[(u8)i]->owner = owner;
}

u8 func_002DF2F0(UnkScriptThreads *threads, s32 i) {
    if ((u8)i == 0xFE) {
        i = (u8)threads->last;
    } else if ((u8)i == 0xFF) {
        i = (u8)threads->cur;
    }
    return threads->items[(u8)i]->owner;
}

#ifdef NON_MATCHING
/* The first live thread of `owner`, other than the current one. */
s32 func_002DF330(UnkScriptThreads *threads, s32 owner) {
    s32 i;

    for (i = 0; i < 0xFF; i++) {
        UnkScriptThread *thread = threads->items[i];

        if (thread != NULL && i != threads->cur && owner == thread->owner && !(thread->flags & 1)) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DF330);
#endif

#ifdef NON_MATCHING
/* The first live thread running the same script as thread `i`, other than the current one. */
s32 func_002DF3A0(UnkScriptThreads *threads, s32 i) {
    s32 n;

    if ((u8)i == 0xFE) {
        i = (u8)threads->last;
    } else if ((u8)i == 0xFF) {
        i = (u8)threads->cur;
    }
    for (n = 0; n < 0xFF; n++) {
        UnkScriptThread *thread = threads->items[n];

        if (thread != NULL && n != threads->cur && threads->items[(u8)i]->start == thread->start) {
            return n;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DF3A0);
#endif

#ifdef NON_MATCHING
/* The first free slot from `i` to `end`. */
s32 func_002DF430(UnkScriptThreads *threads, s32 i, s32 end) {
    for (; i <= end; i++) {
        if (threads->items[i] == NULL) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DF430);
#endif

s32 func_002DF480(void) {
    return 0x80;
}

/* Jump to a 16-bit offset. */
s32 func_002DF490(void) {
    D_0048FD40.pos = (s16)((D_0048FD40.args[1] << 8) | D_0048FD40.args[0]);
    D_0048FD40.pos += 1;
    return 1;
}

/* Jump to a 32-bit offset. */
s32 func_002DF4E0(void) {
    D_0048FD40.pos = (D_0048FD40.args[3] << 24) | (D_0048FD40.args[2] << 16) | (D_0048FD40.args[1] << 8) | D_0048FD40.args[0];
    D_0048FD40.pos += 1;
    return 1;
}

/* Call: pushes the position. An overflow restarts with script 2. */
s32 func_002DF540(void) {
    if (D_0048FD40.depth == 16) {
        func_002DDF90(2);
    } else {
        u8 *ret = D_0048FD40.code + D_0048FD40.pos;

        D_0048FD4C[D_0048FD40.depth++] = ret;
        D_0048FD40.pos = (D_0048FD40.args[3] << 24) | (D_0048FD40.args[2] << 16) | (D_0048FD40.args[1] << 8) | D_0048FD40.args[0];
        D_0048FD40.pos += 1;
    }
    return 1;
}

/* Return. */
s32 func_002DF600(void) {
    if (D_0048FD40.depth == 0) {
        func_002DDF90(2);
    } else {
        D_0048FD40.pos = 0;
        D_0048FD40.code = D_0048FD40.stack[--D_0048FD40.depth];
    }
    return 1;
}

/* Drops the top of the call stack. */
s32 func_002DF670(void) {
    if (D_0048FD40.depth != 0) {
        D_0048FD40.depth--;
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", func_002DF6A0);

/* Runs script op[0] & 0x7F; with the top bit clear as a call, set as a jump that empties the
 * stack. */
s32 func_002DF8E0(void) {
    if (D_0048FD40.depth == 16) {
        func_002DDF90(2);
    } else {
        s32 code = D_0048FD40.args[0];

        if (code < 0x80) {
            u8 *ret = D_0048FD40.code + D_0048FD40.pos;

            D_0048FD4C[D_0048FD40.depth++] = ret;
        } else {
            D_0048FD40.depth = 0;
        }
        D_0048FD40.code = (u8 *)D_0044D070 + D_0044D070[D_0048FD40.args[0] & 0x7F];
        D_0048FD40.pos = 0;
    }
    return 1;
}

