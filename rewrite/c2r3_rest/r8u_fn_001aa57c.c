/* GT PSP EBOOT 0x001aa57c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a7370(void * p0, u32 p1);
extern u32 r8u_call_001a7b0c(u32 p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0, void * p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a10bc[];
extern u8 r8u_data_004a10c4[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001aa57c(u32 * self, u32 value2, s32 value3, R8uV001aa57c_1 * fourth)
{
    R8uV001aa57c_0 * tmp = 0;
    R8uV001aa57c_1 * ptr = 0;
    u8 ptr2[4];
    void * tmp2 = 0;
    u32 tmp3 = 0;
    s32 tmp4 = 0;
    GT_PTR32(void) ptr3[4];
    s32 tmp5 = 0;

    if (0 < value3) {
        ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_004a10bc, (void *)0);
            tmp5 = r8u_scalar_00000000;
        }  else {
            tmp = GT_LOAD_P(void, ptr->f_0);
        }
        r8u_vcfn_001aa57c_1(GT_LOAD_P(void, tmp->f_c), ptr3, ptr);
        r8u_call_001a7370(&tmp4,value2);
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_004a10c4,GT_LOAD_P(void, ptr3[0]));
        }
        tmp5 = r8u_call_001a7b0c(tmp4,GT_LOAD_P(void, ptr3[0]));
        r8u_call_002579ec(&tmp4);
        if (tmp5 != 0) {
            tmp2 = r8u_word_ptr(tmp5);
            r8u_call_00257ab8(&tmp3,&tmp2);
            if (self != (void *)&tmp3) {
                r8u_call_00257ad8(self,tmp3);
            }
            r8u_call_002579ec(&tmp3);
        }
        if (((void *)(GT_LOAD_P(void, ptr3[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp5 = r8u_call_0035c804(GT_LOAD_P(void, ptr3[0]) + -4,0xffffffff), tmp5 < 1)) {
            r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr3[0]) + -0xc),ptr2);
        }
    }
    return;
}