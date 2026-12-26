/* GT PSP EBOOT 0x00470b00 - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_00360654(void * p0, u32 p1);
extern u8 r8u_data_00573498[];

void r8u_fn_00470b00(u32 * self, u32 value2)
{
    s32 tmp;

    if ((self == (void *)r8u_data_00573498) || (tmp = r8u_call_0035c804((void *)(((u32 *)self)+ 2),0xffffffff), 0 < tmp)) {
        return;
    }
    r8u_call_00360654(self,value2);
    return;
}