/* GT PSP EBOOT 0x00193c1c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00161ce0(u32 p0);
extern void * r8u_call_00164c84(u32 p0);
extern u32 r8u_call_00165330(void * p0);
extern void r8u_call_001926dc(void * p0, void * p1, u32 p2, u32 p3);
extern u32 r8u_call_0019f130(u32 p0);
extern u32 r8u_call_001b94dc(void * p0);
extern void r8u_call_00257930(void * p0);
extern void r8u_call_00257a08(u32 p0);

u32 r8u_fn_00193c1c(R8uV00193c1c_0 * value, u32 value2, u32 value3)
{
    void * tmp = 0;
    void * tmp2 = 0;
    s32 tmp3 = 0;

    (void)tmp;

    tmp3 = r8u_call_00165330(value);
    if (tmp3 == 0) {
        if (GT_LOAD_P(R8uV00193c1c_1, value->f_154) != 0) {
            if (GT_LOAD_P(R8uV00193c1c_1, value->f_154)->f_4 == 0) {
                return 0;
            }
            if (GT_LOAD_P(R8uV00193c1c_1, value->f_154) == 0) {
                return 0;
            }
            r8u_call_001926dc(value,GT_LOAD_P(R8uV00193c1c_1, value->f_154),value2,value3);
            return 1;
        }
    }  else {
        tmp3 = r8u_call_001b94dc(value);
        if (tmp3 == 0) {
            return 0;
        }
        tmp3 = r8u_call_0019f130(tmp3);
        if (tmp3 != 0) {
            do {
                tmp2 = r8u_call_00164c84(tmp3);
                if (tmp2 != 0) {
                    if (tmp3 == 0) {
                        tmp2 = GT_LOAD_P(R8uV00193c1c_1, value->f_154);
                    }  else {
                        r8u_call_00257a08(tmp3);
                        tmp2 = GT_LOAD_P(R8uV00193c1c_1, value->f_154);
                    }
                    if (tmp2 == 0) {
                        GT_STORE_P(value->f_154 , (void *)r8u_word_ptr(tmp3));
                    }  else {
                        r8u_call_00257930(GT_LOAD_P(R8uV00193c1c_1, value->f_154));
                        GT_STORE_P(value->f_154 , (void *)r8u_word_ptr(tmp3));
                    }
                    r8u_call_001926dc(value,tmp3,value2,value3);
                    return 1;
                }
                tmp3 = r8u_call_00161ce0(tmp3);
            }  while (tmp3 != 0);
            return 0;
        }
    }
    return 0;
}