/* GT PSP EBOOT 0x001906bc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001feb98(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern u8 r8u_data_004c4ec0[];
extern u8 r8u_data_004c5118[];
extern u8 r8u_data_004f2ed8[];

void r8u_fn_001906bc(R8uV001906bc_0 * self)
{
    r8u_call_001feb98(self);
    GT_STORE_P(self->f_0 , r8u_data_004c4ec0);
    GT_STORE_P(self->f_38 , r8u_data_004c5118);
    r8u_call_00257ab8((void *)(((u32 *)self)+ 0x46),r8u_data_004f2ed8);
    r8u_call_00257ab8((void *)(((u32 *)self)+ 0x47),r8u_data_004f2ed8);
    return;
}