/* GT PSP EBOOT 0x00184f44 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0017f440(void * p0);
extern void r8u_call_0017ff74(void * p0, void * p1);
extern void r8u_call_001a5478(void * p0, void * p1);

void r8u_fn_00184f44(R8uV00184f44_0 * value, R8uV00184f44_x * other, u32 value3)
{
  (void) value3;
    r8u_vcfn_00184f44_1(GT_LOAD_P(void, GT_LOAD_P(R8uV00184f44_1, other->f_0)->f_110), other, value->f_1e4);
    r8u_call_0017ff74((void *)(((u8 *)value)+ 0xf0),other);
    r8u_call_001a5478(other,(void *)(((u8 *)value)+ 500));
    r8u_call_0017f440((void *)(((u8 *)value)+ 0xf0));
    r8u_vcfn_00184f44_2(GT_LOAD_P(void, GT_LOAD_P(R8uV00184f44_1, other->f_0)->f_114), other);
    return;
}