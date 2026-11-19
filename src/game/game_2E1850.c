#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"

/* Handlers 50-113 of the battle opcode script_op_battle (jtbl_004410D0; docs/game-engine.md, "Event
 * scripts"): actors settling onto the board, actor searches, HP tests after damage, player tests and
 * the attack in progress at g_attack (its side states and flags). Many handlers only return 1 or
 * skip their operands. Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* A grid of the board (view; game_35A270 has the full one): its width in the first byte. */
typedef struct BoardGrid {
    /* 0x0 */ u8 width;
} BoardGrid;

/* A cell of the board's current grid (16 bytes; view). */
typedef struct BoardCell {
    /* 0x0 */ char pad0[0xC];
    /* 0xC */ s8 height;
    /* 0xD */ char padD[3];
} BoardCell;

/* The board at g_board (view). */
typedef struct Board {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ BoardGrid *grids[8];
    /* 0x24 */ s32 gridIndex;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ BoardCell *cells;
} Board;

/* A 0x1C-byte card record of g_card_data (view). */
typedef struct UnkCardStats {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ char pad0E[0xE];
} UnkCardStats;

extern "C" {

extern UnkCardStats g_card_data[];
extern u8 g_actor_iter;
extern u16 g_selected_actor;
extern Board *g_board;

void actors_end_turn(void);
s32 actor_resolve_code(s32 code, s32 start);
void actor_sync_entry(UnkActor *actor);
s32 script_op_4410D0_50(void); s32 script_op_actors_settle(void); s32 script_op_4410D0_52(void); s32 script_op_4410D0_53(void);
s32 script_op_4410D0_54(void); s32 script_op_actors_end_turn(void); s32 script_op_4410D0_56(void); s32 script_op_4410D0_57(void);
s32 script_op_actor_find_next(void); s32 script_op_4410D0_59(void); s32 script_op_4410D0_60(void); s32 script_op_4410D0_61(void);
s32 script_op_4410D0_62(void); s32 script_op_4410D0_63(void); s32 script_op_jump_on_hp_left(void); s32 script_op_4410D0_65(void);
s32 script_op_4410D0_66(void); s32 script_op_4410D0_67(void); s32 script_op_4410D0_68(void); s32 script_op_4410D0_69(void);
s32 script_op_4410D0_70(void); s32 script_op_4410D0_71(void); s32 script_op_4410D0_72(void); s32 script_op_4410D0_73(void);
s32 script_op_4410D0_74(void); s32 script_op_4410D0_75(void); s32 script_op_jump_on_survivor(void); s32 script_op_4410D0_77(void);
s32 script_op_jump_on_player(void); s32 script_op_4410D0_79(void); s32 script_op_4410D0_80(void); s32 script_op_jump_if_selected_index(void);
s32 script_op_4410D0_82(void); s32 script_op_4410D0_83(void); s32 script_op_4410D0_84(void); s32 script_op_4410D0_85(void);
s32 script_op_4410D0_86(void); s32 script_op_4410D0_87(void); s32 script_op_4410D0_88(void); s32 script_op_4410D0_89(void);
s32 script_op_4410D0_90(void); s32 script_op_4410D0_91(void); s32 script_op_4410D0_92(void); s32 script_op_4410D0_93(void);
s32 script_op_4410D0_94(void); s32 script_op_attack_settle(void); s32 script_op_4410D0_96(void); s32 script_op_attack_set_actor(void);
s32 script_op_4410D0_98(void); s32 script_op_4410D0_99(void); s32 script_op_4410D0_100(void); s32 script_op_4410D0_101(void);
s32 script_op_4410D0_102(void); s32 script_op_4410D0_103(void); s32 script_op_4410D0_104(void); s32 script_op_jump_on_attack_flag(void);
s32 script_op_attack_copy_pose(void); s32 script_op_4410D0_107(void); s32 script_op_4410D0_108(void); s32 script_op_4410D0_109(void);
s32 script_op_attack_recalc(void); s32 script_op_4410D0_111(void); s32 script_op_4410D0_112(void); s32 script_op_4410D0_113(void);

}

s32 script_op_4410D0_50(void) {
    return 1;
}

/* Lowers every live actor that stands more than 1.0 above 1.25 times its cell's height by 1.0 a
 * call (actor_sync_entry); returns 0x80 while one moved, 0x81 when all are down. */
#ifdef NON_MATCHING
s32 script_op_actors_settle(void) {
    UnkActor *actor;
    u8 moving = 0;
    s32 i;

    switch (g_script_data.step) {
    case 0:
        g_script_data.step++;
    }
    for (i = 0; i < 32; i++) {
        if ((actor = &g_board_actors[i])->flags & 1) {
            igVec3f pos;
            igVec3f *p = &pos;
            f32 height;

            p->x = actor->cur.pos.x;
            p->y = actor->cur.pos.y;
            p->z = actor->cur.pos.z;
            height = 1.25f * g_board->cells[(s16)(pos.x / 10.0f) +
                                               (s16)(pos.z / 10.0f) * g_board->grids[g_board->gridIndex]->width]
                                 .height;
            if (pos.y - 1.0 > height) {
                p->y -= 1.0f;
                actor_sync_entry(actor);
                moving = 1;
            }
        }
    }
    return moving ? 0x80 : 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", script_op_actors_settle);
#endif

s32 script_op_4410D0_52(void) {
    return 1;
}

s32 script_op_4410D0_53(void) {
    return 0x80;
}

s32 script_op_4410D0_54(void) {
    return 1;
}

/* Calls actors_end_turn; returns 1. */
s32 script_op_actors_end_turn(void) {
    actors_end_turn();
    return 1;
}

s32 script_op_4410D0_56(void) {
    return 1;
}

/* Sets the u16 at 0x12 of an actor's card record when op[1] is 0x1E; skips 4 or 2 operand bytes. */
s32 script_op_4410D0_57(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[op[0]];

    switch (op[1]) {
    case 0x1E:
        actor->info->unk12 = (op[3] << 8) | op[2];
        g_script_data.pos += 4;
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Steps g_actor_iter (from 0, or on from the last, by op[2] bit 0) to the next live visible actor of
 * owner op[3] and makes it the selected one; jumps when there is none. */
#ifdef NON_MATCHING
s32 script_op_actor_find_next(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 owner = op[3];

    if (op[2] & 1) {
        g_actor_iter++;
    } else {
        g_actor_iter = 0;
    }
    for (; g_actor_iter < 32; g_actor_iter++) {
        if ((g_board_actors[g_actor_iter].flags & 1) && (g_board_actors[g_actor_iter].flags & 2) &&
            (u8)owner == g_board_actors[g_actor_iter].info->owner) {
            D_00503230.selected = g_actor_iter;
            g_script_data.pos += 4;
            return 1;
        }
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", script_op_actor_find_next);
#endif

/* Counts vars.unk14A up; returns 1. */
s32 script_op_4410D0_59(void) {
    g_battle_state.vars.unk14A++;
    return 1;
}

s32 script_op_4410D0_60(void) {
    return 1;
}

s32 script_op_4410D0_61(void) {
    return 1;
}

s32 script_op_4410D0_62(void) {
    return 1;
}

s32 script_op_4410D0_63(void) {
    return 1;
}

/* Jumps when an actor's HP left after the attacker state's damage (0x06, or 0x0A when op[0] is
 * set) is below a percentage of its full HP. */
s32 script_op_jump_on_hp_left(void) {
    s32 left;
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[(u8)actor_resolve_code(op[1], 0)];
    AttackSideState *state = &g_attack.attackerState;

    if (op[0] != 0) {
        left = actor->info->hp - state->unk0A;
    } else {
        left = actor->info->hp - state->damage;
    }
    if (left < 0) {
        left = 0;
    }
    if (left * 100 / actor->maxHp < op[2]) {
        g_script_data.pos = (s16)((op[4] << 8) | op[3]);
        g_script_data.pos += 5;
    } else {
        g_script_data.pos += 5;
    }
    return 1;
}

s32 script_op_4410D0_65(void) {
    return 1;
}

s32 script_op_4410D0_66(void) {
    return 1;
}

s32 script_op_4410D0_67(void) {
    return 1;
}

s32 script_op_4410D0_68(void) {
    return 1;
}

s32 script_op_4410D0_69(void) {
    return 1;
}

s32 script_op_4410D0_70(void) {
    return 1;
}

s32 script_op_4410D0_71(void) {
    return 1;
}

s32 script_op_4410D0_72(void) {
    return 1;
}

s32 script_op_4410D0_73(void) {
    return 1;
}

/* Stores an operand byte at g_attack + 0x6A; returns 1. */
s32 script_op_4410D0_74(void) {
    g_attack.unk6A = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4410D0_75(void) {
    return 1;
}

/* Jumps on which of the attacker and target still have HP: both, either gone, or only one (checked
 * against an actor index). */
#ifdef NON_MATCHING
s32 script_op_jump_on_survivor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 ok = 0;
    u8 a = ((u32)g_attack.attacker - (u32)g_board_actors) / sizeof(UnkActor);
    u8 b = ((u32)g_attack.target - (u32)g_board_actors) / sizeof(UnkActor);

    switch (op[2]) {
    case 0:
        if (g_attack.attacker->info->hp > 0 && g_attack.target->info->hp > 0) {
            ok = 1;
        }
        break;
    case 1:
        if (g_attack.attacker->info->hp == 0 || g_attack.target->info->hp == 0) {
            ok = 1;
        }
        break;
    case 2:
        if (g_attack.attacker->info->hp > 0 && g_attack.target->info->hp == 0 && a == op[3]) {
            ok = 1;
        }
        if (g_attack.attacker->info->hp == 0 && g_attack.target->info->hp > 0 && b == op[3]) {
            ok = 1;
        }
        break;
    case 3:
        if (g_attack.attacker->info->hp > 0 && g_attack.target->info->hp == 0 && b == op[3]) {
            ok = 1;
        }
        if (g_attack.attacker->info->hp == 0 && g_attack.target->info->hp > 0 && a == op[3]) {
            ok = 1;
        }
        break;
    }
    if (ok) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", script_op_jump_on_survivor);
#endif

s32 script_op_4410D0_77(void) {
    return 1;
}

/* Jumps when the current player (& 3) is the operand's player; operand bit 7 negates. */
s32 script_op_jump_on_player(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 player = op[2] & 3;

    if (op[2] & 0x80) {
        if ((g_battle_state.vars.side & 3) != player) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    } else if ((g_battle_state.vars.side & 3) == player) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_4410D0_79(void) {
    return 1;
}

s32 script_op_4410D0_80(void) {
    return 1;
}

/* Jumps to an absolute offset when g_selected_actor is op[0]. */
s32 script_op_jump_if_selected_index(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (g_selected_actor == op[0]) {
        g_script_data.pos = (s16)((op[2] << 8) | op[1]) + 3;
    } else {
        g_script_data.pos += 3;
    }
    return 1;
}

s32 script_op_4410D0_82(void) {
    return 1;
}

s32 script_op_4410D0_83(void) {
    return 1;
}

s32 script_op_4410D0_84(void) {
    return 1;
}

/* Adds each live actor's card value (g_card_data[id] + 0x0C) of the current player to the player's
 * 0x8C8 counter, stopping at its limit 0x8CA; returns 1. */
#ifdef NON_MATCHING
s32 script_op_4410D0_85(void) {
    if (g_battle_state.vars.side < 2) {
        UnkActor *actor = g_board_actors;
        UnkPlayer *player = &g_battle_state.players[g_battle_state.vars.side];
        s32 i;

        for (i = 0; i < 32; i++, actor++) {
            UnkActorInfo *info;

            if (!(actor->flags & 1)) {
                continue;
            }
            info = actor->info;
            if (g_battle_state.vars.side != info->owner || info->bits10.bit3) {
                continue;
            }
            player->unk00 += g_card_data[info->id].unk0C;
            if (!(player->unk00 < player->unk02)) {
                g_battle_state.players[g_battle_state.vars.side].unk00 = g_battle_state.players[g_battle_state.vars.side].unk02;
                break;
            }
        }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", script_op_4410D0_85);
#endif

/* Jumps when the current actor's byte 0x152 equals the operand. */
s32 script_op_4410D0_86(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[D_00503230.current];

    if (actor->unk152 == op[2]) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_4410D0_87(void) {
    return 1;
}

s32 script_op_4410D0_88(void) {
    return 1;
}

s32 script_op_4410D0_89(void) {
    return 1;
}

s32 script_op_4410D0_90(void) {
    return 1;
}

s32 script_op_4410D0_91(void) {
    return 1;
}

s32 script_op_4410D0_92(void) {
    return 1;
}

s32 script_op_4410D0_93(void) {
    return 1;
}

/* Sets or clears the hit bit or bit 1 at 0x14 of the attacker's or the target's state; returns 1. */
#ifdef NON_MATCHING
s32 script_op_4410D0_94(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    AttackSideState *state;

    switch (op[0]) {
    case 0:
        state = &g_attack.attackerState;
        break;
    case 1:
        state = &g_attack.targetState;
        break;
    }
    switch (op[1]) {
    case 0:
        state->hit = 0;
        break;
    case 1:
        state->hit = 1;
        break;
    case 2:
        state->bit14_1 = 0;
        break;
    case 3:
        state->bit14_1 = 1;
        break;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", script_op_4410D0_94);
#endif

/* Settles the attack for the attacker or the target (battle_attack_settle on its state and actor);
 * returns 1. */
s32 script_op_attack_settle(void) {
    AttackSideState *state;
    UnkActor *actor;

    switch (g_script_data.code[g_script_data.pos]) {
    case 0:
        actor = g_attack.attacker;
        state = &g_attack.attackerState;
        break;
    case 1:
        actor = g_attack.target;
        state = &g_attack.targetState;
        break;
    }
    battle_attack_settle(state, actor);
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4410D0_96(void) {
    return 1;
}

/* Makes actor op[1] the attacker (op[0] 0) or the target, giving it actor op[2]'s attack index at
 * 0x1C4; returns 1. */
s32 script_op_attack_set_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *dst = &g_board_actors[op[1]];
    UnkActor *src = &g_board_actors[op[2]];

    dst->attackIndex = src->attackIndex;
    if (op[0] == 0) {
        g_attack.attacker = &g_board_actors[op[1]];
    } else {
        g_attack.target = &g_board_actors[op[1]];
    }
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_4410D0_98(void) {
    return 1;
}

s32 script_op_4410D0_99(void) {
    return 1;
}

s32 script_op_4410D0_100(void) {
    return 1;
}

s32 script_op_4410D0_101(void) {
    return 1;
}

/* Jumps through the table after the opcode by the attack flags' side bits (3-4). */
s32 script_op_4410D0_102(void) {
    return script_jump_table(g_attack.flags.side, 2);
}

/* Jumps when bit 1 of the acting side's state byte 0x14 (attacker, or target when attack flag bit
 * 1 is set) matches the operand's bit 7. */
s32 script_op_4410D0_103(void) {
    s32 want = -1;
    u8 code = g_script_data.code[g_script_data.pos];
    s32 kind = code & 0x7F;
    u8 neg = (code & 0x80) ? 1 : 0;

    switch (kind) {
    case 1:
        if (!g_attack.flags.bit1) {
            want = g_attack.attackerState.bit14_1 ? 1 : 0;
        } else {
            want = g_attack.targetState.bit14_1 ? 1 : 0;
        }
        break;
    }
    if (want >= 0 && want == neg) {
        return script_jump_table(0, 3);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Stores a 16-bit operand at 0x12 of the acting side's state; returns 1. */
s32 script_op_4410D0_104(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 value = (op[1] << 8) | op[0];

    if (!g_attack.flags.bit1) {
        g_attack.attackerState.unk12 = value;
    } else {
        g_attack.targetState.unk12 = value;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Jumps when the attack flag the operand picks (bit 1, 2 or 7 of the flags, bit 0 of flags2)
 * matches the operand's bit 7. */
s32 script_op_jump_on_attack_flag(void) {
    s32 want = -1;
    u8 code = g_script_data.code[g_script_data.pos];
    s32 kind = code & 0x7F;
    u8 neg = (code & 0x80) ? 1 : 0;

    switch (kind) {
    case 1:
        want = g_attack.flags.bit1 ? 1 : 0;
        break;
    case 2:
        want = g_attack.flags.bit2 ? 1 : 0;
        break;
    case 3:
        want = g_attack.flags.bit7 ? 1 : 0;
        break;
    case 4:
        want = g_attack.flags2.bit0 ? 1 : 0;
        break;
    }
    if (want >= 0 && want == neg) {
        return script_jump_table(0, 3);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Makes the actor an actor code names the second attacker or target (attacker2/target2) and copies
 * the attacker's or target's attack index and pose to it; returns 1. */
s32 script_op_attack_copy_pose(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 kind = op[0];
    s32 index = actor_resolve_code(op[1], 0);

    switch (kind) {
    case 0:
        g_attack.attacker2 = &g_board_actors[index];
        g_attack.attacker2->attackIndex = g_attack.attacker->attackIndex;
        UnkActor_copyPose(g_attack.attacker2, g_attack.attacker);
        break;
    case 1:
        g_attack.target2 = &g_board_actors[index];
        g_attack.target2->attackIndex = g_attack.target->attackIndex;
        UnkActor_copyPose(g_attack.target2, g_attack.target);
        break;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4410D0_107(void) {
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4410D0_108(void) {
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4410D0_109(void) {
    g_script_data.pos += 3;
    return 1;
}

/* Recomputes the attack (battle_attack_calc and battle_attack_roll with id 0) into attackerState;
 * returns 0x81. */
s32 script_op_attack_recalc(void) {
    battle_attack_calc(&g_attack.attackerState, g_attack.attacker, g_attack.target, 0, 0);
    battle_attack_roll(&g_attack.attackerState, g_attack.attacker, g_attack.target, 0, 0);
    return 0x81;
}

s32 script_op_4410D0_111(void) {
    return 1;
}

s32 script_op_4410D0_112(void) {
    return 1;
}

s32 script_op_4410D0_113(void) {
    g_script_data.pos += 4;
    return 1;
}
