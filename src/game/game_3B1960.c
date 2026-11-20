#include "common.h"
#include "game/shop.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/ranks.h"
extern "C" void ai_rank_attackers(void);
extern "C" UnkActor D_004FEC70[];

/* Event-script opcode handlers for the shop and the monsters' level-ups (docs/game-engine.md,
 * "Event scripts"), and from func_003B84C0 a 0x30-byte loader object. Compiled as C++, so the
 * func_XXXXXXXX names are declared extern "C" below. */

/* The 0x30-byte object at g_file_queue (func_003B84C0, func_003B8540). */
extern "C" u16 D_00486652;
extern "C" void snd_channel_play_scaled(u32 sound, u8 a, u8 b, f32 volume);
typedef struct UnkLoader {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
} UnkLoader;

/* The state of the shop opcodes (D_00504170; view). */
typedef struct UnkShopState {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ char pad06[2];
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ u8 unk0E;
    /* 0x0F */ char pad0F;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ char pad12;
    /* 0x13 */ u8 unk13;
} UnkShopState;

/* A 0x54-byte record of the battle state (D_004906C0; view). */
typedef struct UnkScriptRecord {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ char pad0A[6];
    /* 0x10 */ u32 money;
} UnkScriptRecord;

/* Two 0x158-byte entries with three settings at 0x00, 0x04 and 0x06 (D_00486672; view). */
typedef struct UnkScreenEntry {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ char pad08[0x150];
} UnkScreenEntry;

extern "C" {
extern UnkActor g_board_actors[];
extern u16 g_selected_actor;
extern u8 D_004933B0[];
extern UnkShopState D_00504170;
extern u16 D_00504190;
extern u8 D_00504192;
extern u8 D_00504193;
extern UnkScreenEntry D_00486672[2];
extern u8 D_00490680;
extern UnkLoader *g_file_queue;
extern u8 D_005051AA;
extern u8 D_005051AB;
extern u8 D_005051A3[];
extern s32 (*jtbl_00424B70[])(void);

s32 actor_resolve_code(s32 code, s32 start);
s32 actor_find_by_owner(s32 owner, s32 start);
void flag_set(u16 flag);
void flag_clear(u16 flag);
s32 flag_test(u16 flag);
s32 flag_get_number(u16 first, u16 count);
void battle_card_set_level(u8 actor, u16 id, u8 level, u8 exp);
void func_00393C50(void);
void *__nw__FUi(u32 size);
void file_queue_update(UnkLoader *loader);

s32 script_op_424660_5(void);
s32 script_op_424660_6(void);
s32 script_op_424660_7(void);
s32 script_op_424660_14(void);
s32 script_op_424660_17(void);
s32 script_op_424660_18(void);
s32 script_op_424660_20(void);
s32 script_op_424B70_1(void);
s32 script_op_424660_26(void);
s32 script_op_424660_35(void);
s32 script_op_424660_23(void);
s32 script_op_424660_27(void);
s32 script_op_424660_28(void);
s32 script_op_424660_30(void);
s32 script_op_424660_31(void);
s32 script_op_424660_33(void);
s32 script_op_424660_34(void);
s32 script_op_424660_38(void);
s32 script_op_424660_39(void);
s32 script_op_424660_40(void);
s32 script_op_424660_42(void);
s32 script_op_424660_43(void);
s32 script_op_424660_44(void);
s32 script_op_424660_46(void);
s32 script_op_424660_47(void);
s32 func_003B7810(void);
s32 script_op_424B70_0(void);
s32 script_op_424B70_2(void);
s32 script_op_424B70_8(void);
s32 script_op_424B70_9(void);
s32 script_op_424B70_10(void);
s32 script_op_424B70_11(void);
s32 script_op_424B70_12(void);
s32 script_op_424B70_13(void);
s32 script_op_424B70_14(void);
s32 script_op_424B70_15(void);
void func_003B84C0(void);
void func_003B8510(void);
UnkLoader *func_003B8540(UnkLoader *loader);
}

s32 script_op_424660_5(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor;
    flag_clear(0x4C9);
    if (*op == 0) {
        actor = g_attack.attacker;
    } else if (*op == 1) {
        actor = g_attack.target;
    } else {
        actor = &g_board_actors[g_selected_actor];
    }
    while (actor->info->exp >= 100) {
        actor->info->exp -= 100;
        actor->info->level += 1;
        if (actor->info->level >= 9) {
            flag_set(0x4C9);
        }
    }
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_424660_6(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (g_selected_actor == 0 || g_selected_actor == 0x10) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

s32 script_op_424660_7(void) {
    D_00504170.unk04 = 0;
    D_00504170.unk02 = 0;
    D_00504170.unk00 = 0;
    D_00504170.unk0C = 0;
    D_00504170.unk10 = 3;
    return 1;
}

#ifdef NON_MATCHING
extern "C" s32 script_op_424660_8(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkBattleCursor *cursor = g_battle_mgr->cursor;
    u8 idx = g_selected_actor / 2;
    u8 changed = 0;

    if (D_00486652 & 0x10) {
        changed = 1;
        if (cursor->value > 0) {
            cursor->value--;
        } else {
            cursor->value = 2;
        }
        cursor->unk0C = cursor->value;
        snd_channel_play_scaled(0, 0x40, 0, 120.0f);
    } else if (D_00486652 & 0x40) {
        changed = 1;
        if (cursor->value < 2) {
            cursor->value++;
        } else {
            cursor->value = 0;
        }
        cursor->unk0C = cursor->value;
        snd_channel_play_scaled(0, 0x40, 0, 120.0f);
    } else if (D_00486652 & 0x20) {
        if (D_00504170.unk10 > 0) {
            switch (cursor->value) {
            case 0:
                if (D_00504170.unk02 + g_battle_state.players[idx].unk24_4 < 10) {
                    D_00504170.unk02++;
                    changed = 1;
                    D_00504170.unk10--;
                    snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                } else {
                    snd_channel_play_scaled(3, 0x40, 0, 120.0f);
                }
                break;
            case 1:
                if (D_00504170.unk00 + g_battle_state.players[idx].unk25_0 < 10) {
                    D_00504170.unk00++;
                    changed = 1;
                    D_00504170.unk10--;
                    snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                } else {
                    snd_channel_play_scaled(3, 0x40, 0, 120.0f);
                }
                break;
            case 2:
                if (D_00504170.unk0C + g_battle_state.players[idx].unk24_0 < 10) {
                    D_00504170.unk0C++;
                    D_00504170.unk10--;
                    changed = 1;
                    snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                } else {
                    snd_channel_play_scaled(3, 0x40, 0, 120.0f);
                }
                break;
            }
        } else {
            snd_channel_play_scaled(3, 0x40, 0, 120.0f);
        }
    } else if (D_00486652 & 0x80) {
        switch (cursor->value) {
        case 0:
            if (D_00504170.unk02 > 0) {
                D_00504170.unk02--;
                changed = 1;
                D_00504170.unk10++;
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            } else {
                snd_channel_play_scaled(3, 0x40, 0, 120.0f);
            }
            break;
        case 1:
            if (D_00504170.unk00 > 0) {
                D_00504170.unk00--;
                changed = 1;
                D_00504170.unk10++;
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            } else {
                snd_channel_play_scaled(3, 0x40, 0, 120.0f);
            }
            break;
        case 2:
            if (D_00504170.unk0C > 0) {
                D_00504170.unk0C--;
                D_00504170.unk10++;
                changed = 1;
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            } else {
                snd_channel_play_scaled(3, 0x40, 0, 120.0f);
            }
            break;
        }
    } else if (D_00486652 & 8) {
        if (D_00504170.unk10 == 0) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
        g_script_data.pos += 2;
        return 1;
    }
    if (changed) {
        g_script_data.pos += 4;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_8);
#endif

/* NonMatching (docs/hard-functions.md): the actor address is scheduled before the first
 * nibble's load. Script opcode: adds the shop state's counts to the current player's nibbles at
 * 0x24/0x25, then levels the current actor up while its experience is 100 or more (as
 * script_op_424660_5). */
#ifdef NON_MATCHING
extern "C" s32 script_op_424660_9(void) {
    UnkPlayer *player = &g_battle_state.players[(u8)(g_selected_actor / 2)];
    UnkActor *actor = &g_board_actors[g_selected_actor];

    player->unk24_4 += D_00504170.unk02;
    player->unk25_0 += D_00504170.unk00;
    player->unk24_0 += D_00504170.unk0C;
    flag_clear(0x4C9);
    while (actor->info->exp >= 100) {
        actor->info->exp -= 100;
        actor->info->level += 1;
        if (actor->info->level >= 9) {
            flag_set(0x4C9);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_9);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_10);

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_11);

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_12);

#ifdef NON_MATCHING
/* Script opcode: the first live actor of this side's sixteen with 100 experience or more
 * becomes g_selected_actor and the script goes on; with none it jumps by the operand
 * (hard-functions.md: the offset and actor registers swap). */
extern "C" s32 script_op_424660_13(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 start = 0;
    s32 end = 16;
    u8 i;

    if (g_battle_state.vars.side) {
        start += 16;
        end += 16;
    }
    for (i = start; i < end; i++) {
        UnkActor *actor = &g_board_actors[i];
        if ((actor->flags & 1) && actor->info->exp >= 100) {
            g_selected_actor = i;
            g_script_data.pos += 2;
            return 1;
        }
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_13);
#endif

s32 script_op_424660_14(void) {
    UnkActor *actor = &g_board_actors[g_selected_actor];
    actor->info->exp = 0;
    return 1;
}

/* Script opcode: jumps by the s16 operand when the chosen menu entry is 0 with flag 0x15C set,
 * or 0x10 with flag 0x15D set. */
extern "C" s32 script_op_424660_15(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 id = D_004933B0[g_actor_set.menu.index];
    if ((id == 0 && flag_test(0x15C)) || (id == 0x10 && flag_test(0x15D))) {
        g_script_data.pos += (s16)(op[1] << 8 | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_16);

#ifdef NON_MATCHING
s32 script_op_424660_17(void) {
    u32 limit = 99999;
    g_battle_state.players[0].money += D_00504190;
    if (g_battle_state.players[0].money > limit) {
        g_battle_state.players[0].money = limit;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_17);
#endif

s32 script_op_424660_18(void) {
    u8 id = D_004933B0[g_actor_set.menu.index];
    UnkActor *actor = &g_board_actors[id];
    if (actor->flags & 1) {
        D_00503230.current = id;
        flag_set(0x4A9);
    } else {
        flag_clear(0x4A9);
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_19);

s32 script_op_424660_20(void) {
    s32 index = actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    UnkActor *actor;
    g_battle_state.cards[index].flag4 = 1;
    actor = &g_board_actors[index];
    actor->info->bits10.bit4 = 1;
    if ((flag_get_number(0x445, 2) & 0xFFFF) != 2 && index < 16) {
        g_battle_state.items[g_battle_state.cards[index].unk4].unk0_14 = 1;
    }
    g_script_data.pos += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_21);

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_22);

s32 script_op_424660_23(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (D_00504192 < D_00504193) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    }
    g_script_data.pos += 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_24);

extern "C" {
extern u16 D_005051AC;
s32 actor_cell_rule_result(UnkActor *actor);
void actor_clamp_stats(UnkActor *actor);
s32 script_op_424660_25(void);
}
/* The item number of each card record (UnkBattleCard::unk4 from g_battle_state.cards[0]). */
typedef struct UnkCardItem3B4 {
    /* 0x0 */ u8 item;
    /* 0x1 */ char pad1[9];
} UnkCardItem3B4;

extern "C" {
extern u8 g_current_actor;
extern u8 g_battle_player;
extern u8 D_0048FF2E;
extern u16 D_005051A8;
extern s32 D_0048FDB4;
extern s32 D_0048FDB8;
extern s32 D_0048FDBC;
extern UnkCardItem3B4 D_0048FF7C[];
extern UnkBattleState *D_00493350[2];
void actor_set_card(UnkActor *actor, u32 id, s32 arg2);
void func_0038DF20(UnkActor *actor, u8 arg1, s32 arg2);
void func_0038FBE0(UnkActor *actor, s32 arg1);
void battle_card_remove(u16 actor);
void battle_card_add(u8 actor, u16 id, u8 level, u8 exp);
s32 script_op_424660_32(void);
}

#ifdef NON_MATCHING
s32 script_op_424660_25(void) {
    UnkActor *actor;
    u16 id;
    bool found;
    u8 side;

    actor = &g_board_actors[g_selected_actor];
    id = actor_cell_rule_result(actor);
    side = g_battle_player;
    D_005051AC = actor->cost;
    found = false;
    actor->info->level = 1;
    actor->info->exp = 0;
    actor_set_card(actor, id, 1);
    func_0038DF20(actor, D_0048FF2E, 0);
    func_0038FBE0(actor, 1);
    actor->info->unk0C = actor->unk13C;
    actor->info->unk0E = actor->unk13E;
    actor->info->hp = actor->maxHp;
    actor->info->bits10.bit6 = 0;
    actor->info->unk16 = 0;
    actor->info->effectFlags = 0;
    actor->info->effectAmount = 0;
    actor->info->effectCounter = 0;
    actor->info->fields11.state = 0;
    actor_clamp_stats(actor);
    if ((flag_get_number(0x445, 2) & 0xFFFF) == 2) {
        UnkBattleState *state = D_00493350[side];
        UnkBattleItem *item = &state->items[D_0048FF7C[g_selected_actor].item];
        if (item->present && state->parts[item->sub + item->id * 5].flag13) {
            found = true;
        }
    }
    battle_card_remove(g_selected_actor);
    battle_card_add(g_selected_actor, id, 1, 0);
    if ((flag_get_number(0x445, 2) & 0xFFFF) == 2 && found) {
        UnkBattleState *state = D_00493350[side];
        s32 k = D_0048FF7C[g_selected_actor].item;
        if (state->items[k].present) {
            state->parts[state->items[k].sub + state->items[k].id * 5].flag13 = 1;
        }
    }
    D_0048FDB4 = 10;
    D_0048FDB8 = id;
    D_0048FDBC = actor->info->owner;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_25);
#endif

s32 script_op_424660_26(void) {
    s32 index = (u8)actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    UnkActor *actor = &g_board_actors[index];
    actor->info->bits10.bit6 = 0;
    actor->info->unk16 = 0;
    actor->info->effectFlags = 0;
    actor->info->effectAmount = 0;
    actor->info->effectCounter = 0;
    actor->info->fields11.state = 0;
    g_script_data.regs[0].w = 1;
    g_script_data.regs[1].w = actor->info->id;
    if (index >= 16) {
        g_script_data.regs[1].w += 0x200;
    }
    g_script_data.regs[2].w = actor->info->owner;
    g_script_data.regs[2].w |= 0x80;
    g_script_data.regs[3].w = (u8)index;
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_424660_27(void) {
    u8 id = actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    UnkActor *actor = &g_board_actors[id];
    UnkActorInfo *info = actor->info;
    battle_card_set_level(id, info->id, info->level, info->exp);
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_424660_28(void) {
    func_00393C50();
    return 1;
}

/* A 0x10-byte entry of D_005041A0 (script_op_424660_29): a 64-bit mask of actors and two halves. */
typedef struct UnkActorSet {
    /* 0x00 */ u64 mask;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ char pad0C[4];
} UnkActorSet;

/* D_005041A0: the actor sets and the set chosen from them (script_op_424660_29). */
typedef struct UnkActorSets {
    /* 0x0000 */ UnkActorSet sets[0x100];
    /* 0x1000 */ u8 count;
    /* 0x1001 */ u8 chosen;
    /* 0x1002 */ u8 hits;
    /* 0x1003 */ u8 actors[5];
    /* 0x1008 */ u16 unk1008;
    /* 0x100A */ u8 actorCount;
    /* 0x100B */ u8 current;
    /* 0x100C */ u16 unk100C;
} UnkActorSets;

extern "C" UnkActorSets D_005041A0;

#ifdef NON_MATCHING
extern "C" s32 script_op_424660_29(void);
/* Finds the first set of D_005041A0 holding the current actor (g_selected_actor): lists the set's
 * actors (actorCount of them, the current one at index current) and counts in hits the sets
 * from there on that hold the current actor. */
s32 script_op_424660_29(void) {
    s32 i;
    s32 j;
    s32 n;
    u64 bit;

    D_005041A0.actorCount = 0;
    D_005041A0.hits = 0;
    bit = 1 << g_selected_actor;
    for (i = 0; i < D_005041A0.count; i++) {
        if (bit & D_005041A0.sets[i].mask) {
            n = 0;
            for (j = 0; j < 32; j++) {
                if ((1 << j) & D_005041A0.sets[i].mask) {
                    if (g_selected_actor == j) {
                        D_005041A0.current = n;
                    }
                    D_005041A0.actors[n] = j;
                    n++;
                }
            }
            D_005041A0.unk100C = D_005041A0.sets[i].unk0A;
            D_005041A0.chosen = i;
            D_005041A0.hits++;
            D_005041A0.unk1008 = D_005041A0.sets[i].unk08;
            D_005041A0.actorCount = n;
            break;
        }
    }
    for (; i < D_005041A0.count; i++) {
        if (bit & D_005041A0.sets[i].mask) {
            for (j = 0; j < 32; j++) {
                if ((1 << j) & D_005041A0.sets[i].mask) {
                    D_005041A0.hits++;
                    break;
                }
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_29);
#endif

#ifdef NON_MATCHING
s32 script_op_424660_30(void) {
    if (g_script_data.code[g_script_data.pos] == 0) {
        if (D_005051AB > 0) {
            D_005051AB -= 1;
        } else {
            D_005051AB = D_005051AA - 1;
        }
    } else {
        if (D_005051AB + 1 < D_005051AA) {
            D_005051AB += 1;
        } else {
            D_005051AB = 0;
        }
    }
    g_selected_actor = D_005051A3[D_005051AB];
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_30);
#endif

s32 script_op_424660_31(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    switch (D_005051AA) {
    case 2:
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        break;
    case 3:
        g_script_data.pos += 2;
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
        break;
    case 5:
        g_script_data.pos += 4;
        g_script_data.pos += (s16)((op[5] << 8) | op[4]);
        break;
    default:
        g_script_data.pos += 6;
        break;
    }
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_424660_32(void) {
    UnkActor *actor;
    u16 id;
    s32 i;
    bool found;
    u8 side;

    actor = &g_board_actors[g_current_actor];
    found = false;
    id = D_005051A8;
    side = g_battle_player;

    actor->info->level = 1;
    actor->info->exp = 0;
    actor_set_card(actor, id, 1);
    func_0038DF20(actor, D_0048FF2E, 0);
    func_0038FBE0(actor, 1);
    actor->info->hp = actor->maxHp;
    actor->info->unk0E = actor->unk13E;
    actor->info->bits10.bit6 = 0;
    actor->info->unk16 = 0;
    actor->info->effectFlags = 0;
    actor->info->effectAmount = 0;
    actor->info->effectCounter = 0;
    for (i = 0; i < D_005041A0.actorCount; i++) {
        if ((flag_get_number(0x445, 2) & 0xFFFF) == 2) {
            UnkBattleState *state = D_00493350[side];
            s32 k = g_battle_state.cards[D_005041A0.actors[i]].unk4;
            if (state->items[k].present && state->parts[state->items[k].sub + state->items[k].id * 5].flag13) {
                found = true;
            }
        }
        battle_card_remove(D_005041A0.actors[i]);
    }
    battle_card_add(g_current_actor, id, 1, 0);
    if ((flag_get_number(0x445, 2) & 0xFFFF) == 2 && found) {
        UnkBattleState *state = D_00493350[side];
        s32 k = D_0048FF7C[g_current_actor].item;
        if (state->items[k].present) {
            state->parts[state->items[k].sub + state->items[k].id * 5].flag13 = 1;
        }
    }
    D_0048FDB4 = 10;
    D_0048FDB8 = id;
    D_0048FDBC = actor->info->owner;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_32);
#endif

s32 script_op_424660_33(void) {
    return 1;
}

s32 script_op_424660_34(void) {
    return 1;
}

s32 script_op_424660_35(void) {
    s32 index = actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    UnkActor *actor;
    if (index < 16) {
        g_battle_state.cards[index].flag4 = 1;
        actor = &g_board_actors[index];
        actor->info->bits10.bit4 = 1;
        if ((flag_get_number(0x445, 2) & 0xFFFF) == 0 && index < 16) {
            g_battle_state.items[g_battle_state.cards[index].unk4].unk0_14 = 1;
        }
    }
    g_script_data.pos += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_36);

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_37);

s32 script_op_424660_38(void) {
    return 1;
}

s32 script_op_424660_39(void) {
    return 1;
}

s32 script_op_424660_40(void) {
    D_00504170.unk08 = 0xA0;
    D_00504170.unk0A = 0x32;
    D_00504170.unk04 = 0;
    D_00504170.unk02 = 0;
    D_00504170.unk00 = 0;
    D_00504170.unk0C = 0;
    g_battle_state.players[0].money = 0x190;
    D_00504170.unk10 = 0xC8;
    D_00504170.unk0E = 0;
    D_00504170.unk13 = 0;
    D_00486672[0].unk00 = 0xCF0;
    D_00486672[0].unk04 = 0xA;
    D_00486672[0].unk06 = 3;
    D_00486672[1].unk00 = 0xCF0;
    D_00486672[1].unk04 = 0xA;
    D_00486672[1].unk06 = 3;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_41);

s32 script_op_424660_42(void) {
    s32 v;
    g_battle_state.players[0].unk1E = D_00504170.unk0A + D_00504170.unk02;
    g_battle_state.players[0].unk20 = D_00504170.unk08 + D_00504170.unk00;
    v = D_00504170.unk04 + 400;
    if (v < 999) {
        g_battle_state.players[0].money = v;
    } else {
        g_battle_state.players[0].money = 999;
    }
    return 1;
}

s32 script_op_424660_43(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 id = D_004933B0[g_actor_set.menu.index];
    UnkActor *actor = &g_board_actors[id];
    if (actor->flags & 1) {
        D_00503230.current = id;
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

s32 script_op_424660_44(void) {
    g_actor_set.menu.values[0] = 0;
    g_actor_set.menu.values[1] = 0;
    g_actor_set.menu.values[2] = 0;
    g_actor_set.menu.values[3] = 0;
    g_actor_set.menu.values[4] = 0;
    g_actor_set.menu.values[5] = 0;
    D_00490680 = 0x1F;
    D_00486672[0].unk00 = 0xF0;
    D_00486672[0].unk04 = 0x1E;
    D_00486672[0].unk06 = 4;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424660_45);

s32 script_op_424660_46(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 side = 0;
    if (g_battle_state.vars.side != 0) {
        side += 0x10;
    }
    UnkActor *actor = &g_board_actors[side];
    if (actor->flags & 1) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

s32 script_op_424660_47(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[actor_resolve_code(op[0], 0)];
    if ((flag_get_number(0x445, 2) & 0xFFFF) == 2) {
        g_script_data.pos += 3;
        return 1;
    } else if (actor->info->owner != 0) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    } else {
        g_script_data.pos += 3;
        return 1;
    }
}

s32 func_003B7810(void) {
    return jtbl_00424B70[g_script_data.args[0]]();
}

s32 script_op_424B70_0(void) {
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_424B70_1(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = actor_resolve_code(op[0], 0);
    UnkActor *actor;
    g_battle_state.cards[index].level = op[1];
    if (g_battle_state.cards[index].exp != 0) {
        g_battle_state.cards[index].exp += op[2];
    } else {
        g_battle_state.cards[index].exp = op[2];
    }
    actor = &g_board_actors[index];
    actor->info->level = g_battle_state.cards[index].level;
    actor->info->exp = g_battle_state.cards[index].exp;
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_424B70_2(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = actor_resolve_code(op[0], 0);
    u8 flag = op[1];
    UnkActor *actor = &g_board_actors[index];
    UnkActorInfo *info = actor->info;
    info->bits10.bit5 = flag;
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: on every live actor op[1] selects (0xFF: all 32; 0x40..0x7F: the matches of
 * actor_find_by_owner; else the one actor_resolve_code finds), clears (op[0] 0), raises (1, up to 0xFF) or
 * lowers (2, down to 0) its info byte 7. */
extern "C" s32 script_op_424B70_3(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;

    if (op[1] == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(op[1], 0);
    }
    while (i >= 0) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            switch (op[0]) {
            case 0:
                actor->info->unk07 = 0;
                break;
            case 1: {
                u8 *count = &actor->info->unk07;
                s32 n = *count;

                if (n < 0xFF) {
                    *count = n + 1;
                }
                break;
            }
            case 2: {
                u8 *count = &actor->info->unk07;
                s32 n = *count;

                if (n > 0) {
                    *count = n - 1;
                }
                break;
            }
            }
        }
        i++;
        if (op[1] == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (op[1] >= 0x40) {
            if (op[1] < 0x80) {
                i = actor_find_by_owner(op[1] - 0x40, i);
            } else {
                break;
            }
        } else {
            break;
        }
    }
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: selects the live actor with the highest info byte 7 (none: 0xFF); jumps by the
 * operand when one was found. */
extern "C" s32 script_op_424B70_4(void) {
    s32 i;
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 best = 0;

    D_00503230.selected = 0xFF;
    for (i = 0; i < 32; i++) {
        if (g_board_actors[i].flags & 1) {
            if (best < g_board_actors[i].info->unk07) {
                best = g_board_actors[i].info->unk07;
                D_00503230.selected = i;
            }
        }
    }
    if (D_00503230.selected == 0xFF) {
        g_script_data.pos += 2;
    } else {
        g_script_data.pos = (s16)((op[1] << 8) | op[0]);
        g_script_data.pos += 2;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424B70_4);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_424B70_5);

/* Script opcode: sets (op[1] != 0) or clears info bit 7 of an actor: the selected one (op[0]
 * 0xFD), the current one (0xFE) or actor op[0]. */
extern "C" s32 script_op_424B70_6(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 which = op[0];
    UnkActor *actor;

    if (which == 0xFD) {
        actor = &g_board_actors[D_00503230.selected];
    } else if (which == 0xFE) {
        actor = &g_board_actors[D_00503230.current];
    } else {
        actor = &g_board_actors[which];
    }
    if (op[1]) {
        actor->info->bits11.bit7 = 1;
    } else {
        actor->info->bits11.bit7 = 0;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: picks the actor in slots 1-15 (flag bit 0 set, info bit 4 clear) with the
 * lowest byte at D_005097C0.ranks[slot], then skips the 2-byte operand when its info word 8
 * is above 0, else jumps by it. */
extern "C" s32 script_op_424B70_7(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 found;
    UnkActor *actor;
    s32 i;
    u16 best;

    ai_rank_attackers();
    best = 0xFFFF;
    found = best;
    actor = D_004FEC70;
    for (i = 1; i < 16; i++, actor++) {
        if ((actor->flags & 1) && !actor->info->bits10.bit4 && best > D_005097C0.ranks[i]) {
            best = D_005097C0.ranks[i];
            found = i;
        }
    }
    actor = &g_board_actors[found];
    if (actor->info->hp <= 0) {
        g_script_data.pos += (u16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_424B70_8(void) {
    UnkActor *actor = &g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];
    actor->info->hp = actor->maxHp;
    actor->info->fields11.state = 0;
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_424B70_9(void) {
    return 1;
}

s32 script_op_424B70_10(void) {
    return 1;
}

s32 script_op_424B70_11(void) {
    return 1;
}

s32 script_op_424B70_12(void) {
    return 1;
}

s32 script_op_424B70_13(void) {
    return 1;
}

s32 script_op_424B70_14(void) {
    return 1;
}

s32 script_op_424B70_15(void) {
    flag_clear(0x470);
    return 1;
}

void func_003B84C0(void) {
    if (g_file_queue == 0) {
        UnkLoader *loader = (UnkLoader *)__nw__FUi(0x30);
        if (loader != 0) {
            loader = func_003B8540(loader);
        }
        g_file_queue = loader;
    }
}

void func_003B8510(void) {
    if (g_file_queue != 0) {
        file_queue_update(g_file_queue);
    }
}

UnkLoader *func_003B8540(UnkLoader *loader) {
    loader->flags = 0;
    loader->unk04 = 0;
    loader->unk08 = 0;
    loader->unk0C = 0;
    loader->unk10 = 0;
    loader->unk14 = 0;
    loader->unk18 = 0;
    loader->unk1C = 0;
    loader->unk20 = 0;
    loader->unk24 = 0;
    loader->unk28 = 0;
    loader->unk2C = 0;
    return loader;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", func_003B8580);

