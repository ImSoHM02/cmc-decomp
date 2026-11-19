#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/shop.h"
#include "game/battle.h"
extern "C" s32 actor_resolve_code(s32 code, s32 start);

/* The board D_005033A0 as this unit sees it (game/board.h has the full view). */
typedef struct UnkCell38B {
    /* 0x00 */ u16 id;
    /* 0x02 */ char pad02[0xC];
    /* 0x0E */ u8 unk0E_lo : 6;
    /* 0x0E */ u8 blocked : 1;
    /* 0x0E */ u8 unk0E_hi : 1;
    /* 0x0F */ char pad0F;
} UnkCell38B;

typedef struct UnkSize38B {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
} UnkSize38B;

typedef struct UnkBoard38B {
    /* 0x00 */ u32 flags;
    /* 0x04 */ UnkSize38B *sizes[8];
    /* 0x24 */ s32 size;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ UnkCell38B *cells;
} UnkBoard38B;

extern "C" UnkBoard38B *D_005033A0;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

/* Handlers of func_0038C100, one per state. */
extern s32 (*jtbl_00459710[])(void);

s32 func_0038B460(void);
s32 func_0038C100(void);
/* return-1 stubs */
s32 func_0038B760(void);
s32 func_0038B770(void);
s32 func_0038B780(void);
s32 func_0038B790(void);
s32 func_0038B7A0(void);
s32 func_0038B7B0(void);
s32 func_0038B7C0(void);
s32 func_0038B7D0(void);
s32 func_0038B7E0(void);
s32 func_0038B7F0(void);
s32 func_0038B800(void);
s32 func_0038C030(void);
s32 func_0038C040(void);
s32 func_0038C050(void);
s32 func_0038C060(void);
s32 func_0038C070(void);
s32 func_0038C080(void);
s32 func_0038C090(void);
s32 func_0038C0A0(void);
s32 func_0038C0B0(void);
s32 func_0038C0C0(void);
s32 func_0038C0D0(void);
s32 func_0038C0E0(void);
s32 func_0038C0F0(void);
s32 func_0038C130(void);
s32 func_0038C240(void);
s32 func_0038C250(void);
s32 func_0038C260(void);
s32 func_0038C270(void);
s32 func_0038C280(void);
s32 func_0038C290(void);
s32 func_0038C2A0(void);
s32 func_0038C2B0(void);
s32 func_0038C2C0(void);
s32 func_0038C2D0(void);
s32 func_0038C2E0(void);
s32 func_0038C2F0(void);
s32 func_0038C300(void);
s32 func_0038C310(void);
s32 func_0038C320(void);
s32 func_0038C330(void);
s32 func_0038C340(void);
s32 func_0038C350(void);
s32 func_0038C360(void);
s32 func_0038C370(void);
s32 func_0038C380(void);
s32 func_0038C390(void);
s32 func_0038C3A0(void);
s32 func_0038C3B0(void);
s32 func_0038C3C0(void);
s32 func_0038C3D0(void);
s32 func_0038C3E0(void);
s32 func_0038C3F0(void);
void func_003D6FC0(void *obj, s32 value, s32 arg2);
s32 func_0038B810(void);
extern u8 D_004933B0[];
/* The actor sort of game_3D6B00 (func_003D7090 opens it for count entries). */
void func_003D7090(u16 count);
void func_003D70F0(u16 id, s32 key0, s32 key1, s32 key2);
void func_003D71A0(s32 a, s32 b, s32 c);
void func_003D7310(u8 *out);
void func_003D73D0(void);

}

/* Script opcode: jumps by the signed 16-bit offset read from the script (low byte first) when
 * mark bit 0 is set and actor 0 is the current one, or mark bit 16 and actor 16; otherwise
 * steps over the offset. */
extern "C" s32 func_0038B320(void) {
    u8 *p = &D_0048FD40.code[D_0048FD40.pos];

    if ((g_actor_set.mask & 1) && D_00503230.current == 0) {
        D_0048FD40.pos += (s16)((p[1] << 8) | p[0]);
        return 1;
    }
    if ((g_actor_set.mask & 0x10000) && D_00503230.current == 16) {
        D_0048FD40.pos += (s16)((p[1] << 8) | p[0]);
        return 1;
    }
    D_0048FD40.pos += 2;
    return 1;
}

extern "C" s32 func_0038B400(void) {
    func_003D6FC0(&g_actor_set, D_0048FD40.code[D_0048FD40.pos], 1);
    D_0048FD40.pos++;
    return 1;
}

s32 func_0038B460(void) {
    func_003D6FC0(&g_actor_set.mask, D_0048FD40.code[D_0048FD40.pos], 0);
    D_0048FD40.pos++;
    return 1;
}

/* Script opcode: sets bit i of g_actor_set for each placed actor i whose cell has the id read
 * from the script (two bytes, low first). */
extern "C" s32 func_0038B4C0(void) {
    UnkActor *actor = D_004FEA30;
    s32 i;
    u8 *p = &D_0048FD40.code[D_0048FD40.pos];
    UnkBoard38B *board = D_005033A0;
    s32 id = (u16)((p[1] << 8) | p[0]);
    UnkCell38B *cells = board->cells;
    s32 w = board->sizes[board->size]->w;

    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            if ((&cells[(s32)(actor->cur.pos.z / 10.0f) * w])[(s32)(actor->cur.pos.x / 10.0f)].id == (u16)id) {
                g_actor_set.mask |= 1 << i;
            }
        }
    }
    D_0048FD40.pos += 2;
    return 1;
}

/* Sets bit i of g_actor_set for each placed actor i whose cell is not blocked. */
extern "C" s32 func_0038B5C0(void) {
    UnkActor *actor = D_004FEA30;
    s32 i;
    UnkBoard38B *board = D_005033A0;
    UnkCell38B *cells = board->cells;
    s32 w = board->sizes[board->size]->w;

    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            if (!(&cells[(s32)(actor->cur.pos.z / 10.0f) * w])[(s32)(actor->cur.pos.x / 10.0f)].blocked) {
                g_actor_set.mask |= 1 << i;
            }
        }
    }
    return 1;
}

/* Script opcode: jumps by the two-byte offset after its first byte when that byte is the
 * owner of the selected actor's card, else steps over the three bytes. */
extern "C" s32 func_0038B690(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u8 slot = actor_resolve_code(D_00503230.selected, 0);

    if (op[0] == D_004FEA30[slot].info->owner) {
        D_0048FD40.pos += (u16)((op[2] << 8) | op[1]);
        D_0048FD40.pos++;
        return 1;
    }
    D_0048FD40.pos += 3;
    return 1;
}

s32 func_0038B760(void) {
    return 1;
}

s32 func_0038B770(void) {
    return 1;
}

s32 func_0038B780(void) {
    return 1;
}

s32 func_0038B790(void) {
    return 1;
}

s32 func_0038B7A0(void) {
    return 1;
}

s32 func_0038B7B0(void) {
    return 1;
}

s32 func_0038B7C0(void) {
    return 1;
}

s32 func_0038B7D0(void) {
    return 1;
}

s32 func_0038B7E0(void) {
    return 1;
}

s32 func_0038B7F0(void) {
    return 1;
}

s32 func_0038B800(void) {
    return 1;
}

/* Script opcode: sorts the placed actors of the side whose turn it is (16 slots each) by the
 * board mode's key, writes the order to D_004933B0 and stores the count. */
s32 func_0038B810(void) {
    u8 *p = &D_0048FD40.code[D_0048FD40.pos];
    u8 i;
    u8 start;
    u8 end;
    u8 count;
    UnkActor *actor;

    if (*p == 0) {
        g_actor_set.menu.index = 0;
        g_actor_set.menu.unk04 = 0;
        D_004934ED.value = 0;
    }
    start = 0;
    end = 16;
    if (D_0048FDE0.vars.side) {
        start = end;
        end += 16;
    }
    func_003D7090(32);
    count = 0;
    actor = &D_004FEA30[start];
    for (i = start; i < end; i++, actor++) {
        if (actor->flags & 1) {
            UnkActorInfo *info = actor->info;
            s32 id = info->id;
            s32 special;

            count++;
            special = id == 0x115 ? 1 : 0;
            switch (D_004934ED.value) {
            case 0:
                func_003D70F0(i, special, info->level, id);
                break;
            case 1:
                func_003D70F0(i, special, 8 - actor->unk136, id);
                break;
            case 2:
                func_003D70F0(i, special, actor->unk138, id);
                break;
            case 3:
            default:
                func_003D70F0(i, special, (u16)actor->unk140, id);
                break;
            }
        }
    }
    func_003D71A0(1, 1, 0);
    func_003D7310(D_004933B0);
    func_003D73D0();
    if (*p == 0) {
        D_00503230.current = D_004933B0[g_actor_set.menu.index];
    }
    g_actor_set.menu.count = count;
    D_0048FD40.pos++;
    return 1;
}

#ifdef NON_MATCHING
/* The stack actor func_0038BA40 builds to read each listed card's stats: the actor part with the
 * int list behind it (both constructors run, the list's destructor at the end) and its own card
 * data at 0x240. */
struct UnkSortActor : UnkActorBase {
    /* 0x210 */ UnkIntList list;
    /* 0x218 */ char pad218[0x28];
    /* 0x240 */ UnkActorInfo infoData;
};
typedef struct UnkCardListItem {
    /* 0x0 */ u16 id;
    /* 0x2 */ char pad2[4];
} UnkCardListItem;
extern "C" {
extern UnkCardListItem *D_004934B0;
void func_0038D180(UnkActorBase *actor, s32 id, s32 arg2);
void func_003D71A0(s32 a, s32 b, s32 c);
void func_003D7310(u8 *order);
void func_003D73D0(void);
}
/* Script opcode: sorts the g_actor_set.menu.count cards of the list D_004934B0 by a key of the
 * side op[0]'s sort mode (0xFF: mode 0): modes 0-7 rank the card's 0x136 byte from that mode,
 * 8 to 12 pick a stat; writes the order to D_004933B0 and resets the menu position. */
extern "C" s32 func_0038BA40(void) {
    u8 *op = D_0048FD40.code + D_0048FD40.pos;
    UnkSortActor temp;
    u8 mode;
    s32 i;

    if (op[0] == 0xFF) {
        mode = 0;
    } else {
        mode = D_004FDFD0->sides[op[0]]->unk0A;
    }
    temp.info = &temp.infoData;
    func_003D7090(g_actor_set.menu.count);
    for (i = 0; i < g_actor_set.menu.count; i++) {
        u16 id = D_004934B0[i].id;

        temp.info->id = id;
        temp.info->level = 1;
        temp.info->exp = 0;
        temp.info->owner = 0;
        temp.info->bits10.bit3 = 0;
        func_0038D180(&temp, id, 1);
        if (mode < 8) {
            func_003D70F0(i, 8 - (temp.unk136 + 8 - mode) % 8, temp.unk158, id);
        } else {
            switch (mode) {
            case 8:
                func_003D70F0(i, temp.unk158, id, 0);
                break;
            case 9:
                func_003D70F0(i, temp.unk140, temp.unk158, id);
                break;
            case 10:
                func_003D70F0(i, temp.unk14A, temp.unk158, id);
                break;
            case 11:
                func_003D70F0(i, temp.unk14C, temp.unk158, id);
                break;
            case 12:
            default:
                func_003D70F0(i, temp.unk13E, temp.unk158, id);
                break;
            }
        }
    }
    g_actor_set.menu.index = 0;
    g_actor_set.menu.unk04 = 0;
    func_003D71A0(1, 0, 0);
    func_003D7310(D_004933B0);
    func_003D73D0();
    D_0048FD40.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038BA40);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038BCE0);

s32 func_0038C030(void) {
    return 1;
}

s32 func_0038C040(void) {
    return 1;
}

s32 func_0038C050(void) {
    return 1;
}

s32 func_0038C060(void) {
    return 1;
}

s32 func_0038C070(void) {
    return 1;
}

s32 func_0038C080(void) {
    return 1;
}

s32 func_0038C090(void) {
    return 1;
}

s32 func_0038C0A0(void) {
    return 1;
}

s32 func_0038C0B0(void) {
    return 1;
}

s32 func_0038C0C0(void) {
    return 1;
}

s32 func_0038C0D0(void) {
    return 1;
}

s32 func_0038C0E0(void) {
    return 1;
}

s32 func_0038C0F0(void) {
    return 1;
}

s32 func_0038C100(void) {
    return jtbl_00459710[D_0048FD40.args[0]]();
}

s32 func_0038C130(void) {
    return 1;
}

/* Script opcode: steps the board mode value (D_004934ED) up (op[0] == 0) or down, wrapping
 * within op[1] values. */
extern "C" s32 func_0038C140(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 next;

    if (op[0] == 0) {
        next = (u8)D_004934ED.value + 1;
        if (next < op[1]) {
            D_004934ED.value = next;
        } else {
            D_004934ED.value = 0;
        }
    } else {
        next = (u8)D_004934ED.value;
        if (next > 0) {
            D_004934ED.value = next - 1;
        } else {
            D_004934ED.value = op[1] - 1;
        }
    }
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_0038C240(void) {
    return 1;
}

s32 func_0038C250(void) {
    return 1;
}

s32 func_0038C260(void) {
    return 1;
}

s32 func_0038C270(void) {
    return 1;
}

s32 func_0038C280(void) {
    return 1;
}

s32 func_0038C290(void) {
    return 1;
}

s32 func_0038C2A0(void) {
    return 1;
}

s32 func_0038C2B0(void) {
    return 1;
}

s32 func_0038C2C0(void) {
    return 1;
}

s32 func_0038C2D0(void) {
    return 1;
}

s32 func_0038C2E0(void) {
    return 1;
}

s32 func_0038C2F0(void) {
    return 1;
}

s32 func_0038C300(void) {
    return 1;
}

s32 func_0038C310(void) {
    return 1;
}

s32 func_0038C320(void) {
    return 1;
}

s32 func_0038C330(void) {
    return 1;
}

s32 func_0038C340(void) {
    return 1;
}

s32 func_0038C350(void) {
    return 1;
}

s32 func_0038C360(void) {
    return 1;
}

s32 func_0038C370(void) {
    return 1;
}

s32 func_0038C380(void) {
    return 1;
}

s32 func_0038C390(void) {
    return 1;
}

s32 func_0038C3A0(void) {
    return 1;
}

s32 func_0038C3B0(void) {
    return 1;
}

s32 func_0038C3C0(void) {
    return 1;
}

s32 func_0038C3D0(void) {
    return 1;
}

s32 func_0038C3E0(void) {
    return 1;
}

s32 func_0038C3F0(void) {
    return 1;
}
