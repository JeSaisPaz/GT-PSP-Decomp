/* GT PSP EBOOT 0x001a9f70 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a695c(u32 p0, void * p1, void * p2);
extern void r8u_call_001a7370(void * p0, void * p1);
extern u32 r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, void * p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00283eec(void *out_slot, float value);
extern void r8u_call_00294c1c(void * p0, u32 p1);
extern u8 r8u_data_004a10c4[];

u32 r8u_fn_001a9f70(s32 * self, u8 * other)
{
    u32 * ptr = 0;
    void * tmp = 0;
    void * ptr2 = 0;
    void * tmp2 = 0;
    void * tmp3 = 0;
    s32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    GT_PTR32(void) ptr3[3];

    r8u_call_001a7370(&tmp4, other);
    if (tmp4 == 0) {
        r8u_call_00257b7c(r8u_data_004a10c4);
    }
    r8u_call_001a695c(tmp4,&tmp5,&tmp6);
    r8u_call_002579ec(&tmp4);
    r8u_call_00294c1c(ptr3,2);
    ptr = r8u_word_ptr(*(u32 *)(void *)((u8 *)GT_LOAD_P(void, ptr3[0]) + 0x14));
    r8u_call_00283eec(&tmp3, gt_fpu_from_bits(tmp5));
    if (ptr != (void *)&tmp3) {
        r8u_call_00257ad8(ptr,tmp3);
    }
    r8u_call_002579ec(&tmp3);
    tmp = r8u_word_ptr(*(s32 *)(void *)((u8 *)GT_LOAD_P(void, ptr3[0]) + 0x14));
    r8u_call_00283eec(&tmp2, gt_fpu_from_bits(tmp6));
    ptr2 = (void *)((void *)(((u8 *)tmp)+ 4));
    if ((void *)ptr2 != (void *)&tmp2) {
        r8u_call_00257ad8(ptr2,tmp2);
    }
    r8u_call_002579ec(&tmp2);
    if (self != (void *)ptr3) {
        r8u_call_00257ad8(self,GT_LOAD_P(void, ptr3[0]));
    }
    return r8u_call_002579ec(ptr3);
}