/* GT PSP EBOOT 0x00193c1c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void * r8u_call_00161ce0(void * p0);
extern void * r8u_call_00164c84(void * p0);
extern void * r8u_call_00165330(void * p0);
extern void r8u_call_001926dc(void * p0, void * p1, u32 p2, u32 p3);
extern void * r8u_call_0019f130(void * p0);
extern void * r8u_call_001b94dc(void * p0);
extern void r8u_call_00257930(void * p0);
extern void r8u_call_00257a08(void * p0);

u32 r8u_fn_00193c1c(R8uV00193c1c_0 * value, u32 value2, u32 value3)
{
    void * tmp = 0;
    void * tmp2 = 0;

    tmp = r8u_call_00165330(value);
    if (tmp == 0) {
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
        tmp = r8u_call_001b94dc(value);
        if (tmp == 0) {
            return 0;
        }
        tmp = r8u_call_0019f130(tmp);
        if (tmp != 0) {
            do {
                tmp2 = r8u_call_00164c84(tmp);
                if (tmp2 != 0) {
                    if (tmp == 0) {
                        tmp2 = GT_LOAD_P(R8uV00193c1c_1, value->f_154);
                    }  else {
                        r8u_call_00257a08(tmp);
                        tmp2 = GT_LOAD_P(R8uV00193c1c_1, value->f_154);
                    }
                    if (tmp2 == 0) {
                        GT_STORE_P(value->f_154 , tmp);
                    }  else {
                        r8u_call_00257930(GT_LOAD_P(R8uV00193c1c_1, value->f_154));
                        GT_STORE_P(value->f_154 , tmp);
                    }
                    r8u_call_001926dc(value,tmp,value2,value3);
                    return 1;
                }
                tmp = r8u_call_00161ce0(tmp);
            }  while (tmp != 0);
            return 0;
        }
    }
    return 0;
}