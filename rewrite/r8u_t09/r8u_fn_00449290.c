/* GT PSP EBOOT 0x00449290 - translated from EBOOT decompilation */
#include "r8u_t09.h"

extern void * r8u_call_0035e344(u32 p0);
extern void r8u_call_0044923c(void * p0, void * p1, u32 p2);

void * r8u_fn_00449290(R8uV00449290_1 * self)
{
    R8uV00449290_0 * tmp;

    tmp = r8u_call_0035e344(0x10);
    tmp->f_8 = 0;
    self->f_0 = 0;
    self->f_4 = 0;
    self->f_8 = 0;
    r8u_call_0044923c(self,tmp,0);
    self->f_8 = 1;
    return self;
}