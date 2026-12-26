/* GT PSP EBOOT 0x0018af54 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0018a170(void * p0, u32 p1);
extern u32 r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00281b1c(void * p0, u32 p1);
extern u8 r8u_data_0049fc7c[];
extern u8 r8u_data_0049fcb8[];
extern GT_PTR32(void) r8u_scalar_00000000;

u32 r8u_fn_0018af54(u32 * self, u32 value2, s32 value3, R8uV0018af54_3 * fourth)
{
    R8uV0018af54_0 * tmp = 0;
    R8uV0018af54_3 * ptr = 0;
    float tmp2 = 0;
    u32 tmp3 = 0;
    R8uV0018af54_2 * tmp4 = 0;
    R8uV0018af54_1 * tmp5 = 0;
    u32 ptr2[2];
    s32 tmp6 = 0;

    if (value3 < 1) {
        r8u_call_0018a170(&tmp5, value2);
        if (tmp5 == 0) {
            r8u_call_00257b7c(r8u_data_0049fcb8);
            tmp2 = 0.007995678f;
        }  else {
            tmp2 = tmp5->f_1a0;
        }
        r8u_call_00281b1c(ptr2,tmp2 <= 0.0f);
        if (self != (void *)ptr2) {
            r8u_call_00257ad8(self,ptr2[0]);
        }
        r8u_call_002579ec(ptr2);
        return r8u_call_002579ec(&tmp5);
    }  else {
        r8u_call_0018a170(&tmp4, value2);
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_0049fcb8);
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }  else {
            ptr = (void *)GT_LOAD_P(void, fourth->f_0);
        }
        if (ptr == 0) {
            r8u_call_00257b7c(r8u_data_0049fc7c);
            tmp = GT_LOAD_P(void, r8u_scalar_00000000);
        }  else {
            tmp = GT_LOAD_P(void, ptr->f_0);
        }
        tmp6 = r8u_vcfn_0018af54_1(GT_LOAD_P(void, tmp->f_3c), ptr);
        tmp3 = 0;
        if (tmp6 == 0) {
            tmp3 = 0x3f800000;
        }
        tmp4->f_1a0 = tmp3;
        return r8u_call_002579ec(&tmp4);
    }
}