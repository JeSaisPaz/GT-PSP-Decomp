/* GT PSP EBOOT 0x0018dec4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0018de44(void * p0);

u32 r8u_fn_0018dec4(R8uV0018dec4_1 * self, u32 value2)
{
    R8uV0018dec4_0 * tmp = 0;
    u32 tmp2 = 0;
    R8uV0018dec4_3 * ptr = 0;
    s32 tmp3 = 0;

    if (((self->f_60) & 0x40000U) != 0) {
        ptr = (void *)GT_LOAD_P(void, self->f_9c);
        if (ptr == 0) {
            tmp2 = self->f_94;
        }  else {
            if (((ptr->f_60) & 0x40000U) == 0) {
                if (((self->f_60) & 0x80000U) == 0) {
                    r8u_vcfn_0018dec4_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0018dec4_4, ptr->f_0)->f_1b0), ptr);
                    ptr = (void *)GT_LOAD_P(void, self->f_9c);
                }  else {
                    r8u_vcfn_0018dec4_2(GT_LOAD_P(void, GT_LOAD_P(R8uV0018dec4_4, ptr->f_0)->f_1b4), ptr);
                    ptr = (void *)GT_LOAD_P(void, self->f_9c);
                }
                tmp = (R8uV0018dec4_0 *)GT_LOAD_P(R8uV0018dec4_4, ptr->f_0);
            }  else {
                tmp = (R8uV0018dec4_0 *)GT_LOAD_P(R8uV0018dec4_4, ptr->f_0);
            }
            tmp3 = r8u_vcfn_0018dec4_3(GT_LOAD_P(void, tmp->f_1ac), ptr, value2);
            ptr = (void *)GT_LOAD_P(void, self->f_9c);
            if (tmp3 != 0) {
                r8u_vcfn_0018dec4_4(GT_LOAD_P(void, GT_LOAD_P(R8uV0018dec4_4, ptr->f_0)->f_1b8), ptr);
                tmp3 = r8u_vcfn_0018dec4_5(GT_LOAD_P(void, GT_LOAD_P(R8uV0018dec4_2, self->f_0)->f_1a4), self);
                if (tmp3 == 0) {
                    ptr = r8u_word_ptr(*(s32 **)(void *)((u8 *)(GT_LOAD_P(void, self->f_9c)) + 0x54));
                    GT_STORE_P(self->f_9c , ((u8 *)ptr));
                }  else {
                    ptr = r8u_word_ptr(*(s32 **)(void *)((u8 *)(GT_LOAD_P(void, self->f_9c)) + 0x50));
                    GT_STORE_P(self->f_9c , ((u8 *)ptr));
                }
            }
            if (ptr != 0) {
                return 0;
            }
            tmp2 = self->f_94;
        }
        if ((tmp2 == 0) || (tmp = r8u_word_ptr(self->f_a0), self->f_a0 = (void *)(((u8 *)tmp)+ 1U), (void *)(((u8 *)tmp)+ 1U )< tmp2)) {
            r8u_call_0018de44(self);
            return 0;
        }
    }
    return 1;
}