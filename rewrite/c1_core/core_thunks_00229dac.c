/* GT PSP EBOOT 0x00229dac - jump thunk to 0x00229da0 */
#include "c1_core.h"

extern u32 ext_00229da0(void);

u32 core_thunks_00229dac(void)
{
    return ext_00229da0();
}
