/* GT PSP EBOOT 0x0001bc80 - release the global script table and clear both globals. */
#include "r1_core.h"

extern void core_free_table_0035dfc0(u32 value);

void fn_0001bc80(void)
{
    if (core_global_004deacc != 0u)
        core_free_table_0035dfc0(core_global_004deacc);
    core_global_004dead0 = 0u;
    core_global_004deacc = 0u;
}
