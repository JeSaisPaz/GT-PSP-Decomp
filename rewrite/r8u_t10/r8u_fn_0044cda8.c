/* GT PSP EBOOT 0x0044cda8 - translated from EBOOT decompilation */
#include "r8u_t10.h"

extern void r8u_call_00334c78(void * p0, u32 p1, u32 p2, u32 p3);
extern void * r8u_call_0035e344(u32 p0);
extern u8 r8u_data_004d68f8[];
extern u8 r8u_data_004d6908[];

void r8u_fn_0044cda8(R8uV0044cda8_1 * self, u32 value2, u32 value3, u32 value4)
{
    R8uV0044cda8_0 * tmp;

    tmp = r8u_call_0035e344(0x24);
    r8u_call_00334c78(tmp,value2,value3,value4);
    GT_STORE_P(self->f_0 , r8u_data_004d68f8);
    GT_STORE_P(self->f_4 , tmp);
    if (tmp != 0) {
        tmp->f_4 = tmp->f_4 + 1;
    }
    GT_STORE_P(self->f_0 , r8u_data_004d6908);
    return;
}