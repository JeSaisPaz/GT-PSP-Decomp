/* GT PSP EBOOT 0x0044923c - translated from EBOOT decompilation */
#include "r8u_t09.h"

extern void * r8u_call_0044918c(void);

void *r8u_fn_0044923c(R8uV0044923c_0 * self, u32 value2)
{
    void * tmp;

    tmp = r8u_call_0044918c();
    GT_STORE_P(self->f_0 , tmp);
    self->f_4 = value2;
    self->f_8 = 0;
    return tmp;
}