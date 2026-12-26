/* GT PSP EBOOT 0x00161b94 - jump thunk to 0x00161b18 */
#include "c1_core.h"

extern u32 ext_00161b18(void);

u32 core_thunks_00161b94(void)
{
    return ext_00161b18();
}
