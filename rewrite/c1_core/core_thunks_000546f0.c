/* GT PSP EBOOT 0x000546f0 - jump thunk to 0x000546b4 */
#include "c1_core.h"

extern u32 ext_000546b4(void);

u32 core_thunks_000546f0(void)
{
    return ext_000546b4();
}
