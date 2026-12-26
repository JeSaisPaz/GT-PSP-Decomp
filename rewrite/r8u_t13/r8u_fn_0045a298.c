/* GT PSP EBOOT 0x0045a298 - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern u32 r8u_call_00358230(void);
extern u8 r8u_data_004d7870[];

s32 r8u_fn_0045a298(R8uV0045a298_0 * self, s32 value2)
{
    u32 tmp;

    self->f_4 = (u32)(value2 != 0);
    GT_STORE_P(self->f_0 , r8u_data_004d7870);
    tmp = r8u_call_00358230();
    self->f_8 = tmp;
    return tmp;
}