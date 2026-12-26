/* GT PSP EBOOT 0x0019e074 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001d2684(void * p0);
extern void r8u_call_001d36a8(void * p0);
extern void r8u_call_003f1120(void * p0, void * p1, void * p2);
extern u32 r8u_call_003f1450(void * p0, u32 p1, u32 p2);
extern u8 r8u_data_004ca6e0[];

void r8u_fn_0019e074(R8uV0019e074_0 * self, s32 value2, u32 value3)
{
  (void) value3;
    void * tmp = 0;
    R8uV0019e074_2 * ptr = 0;
    u8 * ptr2 = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    u32 tmp7 = 0;
    u32 tmp8 = 0;
    u32 tmp9 = 0;
    u32 tmp10 = 0;
    s32 tmp11 = 0;

    (void)tmp;
    (void)tmp9;
    (void)tmp10;

    if ((value2 < 0) || (tmp11 = r8u_vcfn_0019e074_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019e074_1, self->f_0)->f_1c8)), tmp11 <= value2)) {
        r8u_call_001d36a8(&ptr2);
        ptr = (void *)GT_LOAD_P(void, self->f_ac);
        ptr2 = r8u_data_004ca6e0;
        tmp9 = 0;
        tmp10 = 0;
        if (ptr == (void *)GT_LOAD_P(void, self->f_b0)) {
            r8u_call_003f1120((void *)(((s32 *)self)+ 0x2a),ptr,&ptr2);
        }  else {
            tmp11 = 0;
            if (ptr != 0) {
                ptr->f_c = tmp4;
                ptr->f_10 = tmp5;
                ptr->f_14 = tmp6;
                ptr->f_4 = tmp2;
                ptr->f_8 = tmp3;
                ptr->f_18 = tmp7;
                ptr->f_1c = tmp8;
                GT_STORE_P(ptr->f_0 , r8u_data_004ca6e0);
                ptr->f_24 = 0;
                ptr->f_20 = 0;
                tmp = GT_LOAD_P(void, self->f_ac);
            }
            GT_STORE_P(self->f_ac , (void *)r8u_word_ptr(tmp11 + 0x28));
        }
        ptr2 = r8u_data_004ca6e0;
        r8u_call_001d2684(&ptr2);
    }  else {
        tmp11 = self->f_a8 + value2 * 0x28;
        r8u_call_003f1450((void *)(((s32 *)self)+ 0x2a),tmp11 + 0x28,tmp11);
    }
    return;
}