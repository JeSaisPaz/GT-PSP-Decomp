/* GT PSP EBOOT 0x0045b8a8 - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern void * r8u_call_00331fd8(u32 p0, void * p1);
extern u32 r8u_call_00358230(void);
extern void r8u_call_0035db90(void * p0, u32 p1, u32 p2);
extern void r8u_call_0035dbc8(void * p0);
extern u8 r8u_data_004b17e4[];
extern u8 r8u_data_004b17e8[];
extern u8 r8u_data_004d77c0[];
extern u8 r8u_data_004d7a98[];

void r8u_fn_0045b8a8(R8uV0045b8a8_1 * self, u32 value2, s32 value3)
{
    u32 tmp;
    void * tmp2;

    self->f_4 = (u32)(value3 != 0);
    GT_STORE_P(self->f_0 , r8u_data_004d77c0);
    tmp = r8u_call_00358230();
    self->f_8 = tmp;
    GT_STORE_P(self->f_0 , r8u_data_004d7a98);
    tmp2 = r8u_call_00331fd8(value2,r8u_data_004b17e4);
    if ((tmp2 == 0) || (tmp2 = r8u_call_00331fd8(value2,r8u_data_004b17e8), tmp2 == 0)) {
        return;
    }
    r8u_call_0035dbc8((void *)(((u32 *)self)+ 2));
    r8u_call_0035db90((void *)(((u32 *)self)+ 2),value2,0);
    return;
}