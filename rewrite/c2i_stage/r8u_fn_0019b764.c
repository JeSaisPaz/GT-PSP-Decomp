/* GT PSP EBOOT 0x0019b764 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0019897c(void * p0, u32 p1, void * p2, void * p3, void * p4);
extern void r8u_call_001a5324(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00294c1c(void * p0, u32 p1);

void r8u_fn_0019b764(R8uV0019b764_1 * value, u32 value2)
{
    u32 * ptr = 0;
    u8 ptr2[4];
    void * tmp = 0;
    u32 tmp2 = 0;
    R8uV0019b764_0 * tmp3 = 0;

    if (value->f_168 != 0) {
        r8u_call_00294c1c(&tmp3,1);
        ptr = GT_LOAD_P(void, tmp3->f_14);
        tmp = value;
        r8u_call_00257ab8(&tmp2,&tmp);
        if (ptr != (void *)&tmp2) {
            r8u_call_00257ad8(ptr,tmp2);
        }
        r8u_call_002579ec(&tmp2);
        r8u_call_0019897c(ptr2,value2,value,(void *)(((u8 *)value)+ 0x168),&tmp3);
        r8u_call_001a5324(gt_ptr_from_u32(value2),gt_u32_from_ptr(ptr2));
        r8u_call_002579ec(ptr2);
        r8u_call_002579ec(&tmp3);
    }
    return;
}