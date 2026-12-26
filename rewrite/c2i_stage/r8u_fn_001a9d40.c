/* GT PSP EBOOT 0x001a9d40 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern float r8u_call_001735d8(u32 p0);
extern void r8u_call_00173610(float p0, u32 p1);
extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00283eec(void *out_slot, float value);
extern u8 r8u_data_004a10bc[];
extern u8 r8u_data_004a10c4[];

void r8u_fn_001a9d40(void * self, u32 value2, s32 value3, R8uV001a9d40_0 * fourth)
{
    R8uV001a9d40_0 * ptr = 0;
    float tmp = 0.0f;
    float tmp2 = 0.0f;
    u32 tmp3 = 0;
    GT_PTR32(void) ptr2[3];

    if (value3 == 0) {
        r8u_call_001a7370(ptr2, value2);
        if (GT_LOAD_P(void, ptr2[0]) == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
        }
        tmp = r8u_call_001735d8(*(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x14));
        r8u_call_00283eec(&tmp3, tmp);
        if ((void *)self != (void *)&tmp3) {
            r8u_call_00257ad8(self,tmp3);
        }
        r8u_call_002579ec(&tmp3);
        r8u_call_002579ec(ptr2);
    }  else if (0 < value3) {
        r8u_call_001a7370(ptr2, value2);
        if (GT_LOAD_P(void, ptr2[0]) == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
            ptr = (void *)GT_LOAD_P(R8uV001a9d40_1, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(R8uV001a9d40_1, fourth->f_0);
        }
        tmp = gt_fpu_from_bits(*(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr2[0]) + 0x14));
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
        }
        tmp2 = r8u_vcfn_001a9d40_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a9d40_1, ptr->f_0)->f_54), ptr);
        r8u_call_00173610(tmp2,gt_fpu_bits(tmp));
        r8u_call_002579ec(ptr2);
    }
    return;
}