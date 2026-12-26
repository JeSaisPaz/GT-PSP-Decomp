/* GT PSP EBOOT 0x00031940 - jump thunk to 0x00031934 */
#include "c1_core.h"

extern u32 ext_00031934(void);

u32 core_thunks_00031940(void)
{
    return ext_00031934();
}
