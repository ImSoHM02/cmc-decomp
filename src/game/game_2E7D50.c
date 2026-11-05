#include "common.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

/* Current state of the state machines of func_002C7AA0 and func_002E7D50. */
extern u8 D_0048FDA1;

void func_002E7D50(void);
void func_002E7DA0(void);
void func_002E7DC0(void);
void func_002E7DE0(void);

}

/* Matches, but its handler table template (D_00415ED0) is in the data the image keeps as
 * assembly; it links from C once this unit's .rodata is split. */
#ifdef NON_MATCHING
/* Calls the handler for the current state (D_0048FDA1). */
void func_002E7D50(void) {
    void (*handlers[3])(void) = { func_002E7DA0, func_002E7DC0, func_002E7DE0 };

    handlers[D_0048FDA1]();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E7D50);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E7DA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E7DC0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E7DE0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E7DF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E85E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E8AE0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E8B10);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E8B70);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9000);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E91B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E91C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E91D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9200);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E96C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E96D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E96E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E96F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9700);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9A90);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9F40);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EAC20);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EB3E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EC720);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002ED600);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EE6A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EEC30);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EEFF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EF320);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EFEA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EFEC0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0010);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0080);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F00E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0110);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F06D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F06E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F07C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F07D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0D70);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0E00);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F15C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F1610);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F1620);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F1630);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F1650);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2300);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2380);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F23E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2450);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2500);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2640);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2710);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F28F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F29D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2AA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2AD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2DF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2E80);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2F90);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F3010);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F3180);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F3DA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4170);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4250);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4290);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F42A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F42D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4370);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4A00);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4B70);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4C90);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4CB0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4CD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4CF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4FD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5050);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5190);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F51F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F52A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5310);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F53A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F53E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5400);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5560);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5660);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5770);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F57F0);
