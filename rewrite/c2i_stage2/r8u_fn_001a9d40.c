/* GT PSP EBOOT 0x001a9d40 - translated from EBOOT decompilation */
#include "c2r3_rest.h"
#include "../include/gt_fpu.h"

extern float r8u_call_001735d8(u32 p0);
extern void r8u_call_00173610(float p0, u32 p1);
extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00283eec(float p0, void * p1);
extern u8 r8u_data_004a10bc[];
extern u8 r8u_data_004a10c4[];

void r8u_fn_001a9d40(void * self, u32 value2, s32 value3, R8uV001a9d40_0 * fourth)
{
    R8uV001a9d40_0 * ptr = 0;
    u32 tmp = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    void *ptr2[3];

    if (value3 == 0) {
        r8u_call_001a7370(ptr2, value2);
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
        }
        tmp = r8u_call_001735d8(*(u32 *)(void *)((u8 *)ptr2[0] + 0x14));
        r8u_call_00283eec(gt_fpu_from_bits(tmp),&tmp3);
        if ((void *)self != (void *)&tmp3) {
            r8u_call_00257ad8(self,tmp3);
        }
        r8u_call_002579ec(&tmp3);
        r8u_call_002579ec(ptr2);
    }  else if (0 < value3) {
        r8u_call_001a7370(ptr2, value2);
        if (ptr2[0] == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4);
            ptr = (void *)fourth->f_0;
        }  else {
            ptr = (void *)fourth->f_0;
        }
        tmp = *(u32 *)(void *)((u8 *)ptr2[0] + 0x14);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc);
        }
        tmp2 = r8u_vcfn_001a9d40_1(ptr->f_0->f_54, ptr);
        r8u_call_00173610(gt_fpu_from_bits(tmp2),tmp);
        r8u_call_002579ec(ptr2);
    }
    return;
}