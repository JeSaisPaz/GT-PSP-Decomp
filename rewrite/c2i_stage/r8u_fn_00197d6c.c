/* GT PSP EBOOT 0x00197d6c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00197a84(void * p0, u32 p1);
extern void r8u_call_00197b04(void * p0, void * p1);
extern void r8u_call_001a7370(void * p0, u32 p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257a78(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_0038603c(void * p0, void * p1, u32 p2);
extern u8 r8u_data_004a0750[];

void r8u_fn_00197d6c(u32 value, u32 value2, s32 value3, s32 value4)
{
    void * tmp = 0;
    void * tmp2 = 0;
    R8uV00197d6c_0 * tmp3 = 0;
    R8uV00197d6c_0 * tmp4 = 0;
    u32 tmp5 = 0;
    u8 ptr[8];
    s32 tmp6 = 0;

    (void)value;

    if (1 < value3) {
        r8u_call_00197a84(&tmp4, value2);
        r8u_call_001a7370(&tmp5,value4);
        tmp3 = tmp4;
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_004a0750);
        }
        tmp3->f_28 = tmp5;
        r8u_call_00257a78(ptr,value4 + 4);
        tmp3 = tmp4;
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_004a0750);
        }
        r8u_call_00197b04(tmp3,ptr);
        if (tmp4 == 0) {
            r8u_call_00257b7c(r8u_data_004a0750);
        }
        if (2 < value3) {
            value4 = value4 + 8;
            tmp6 = 2;
            do {
                tmp = GT_LOAD_P(void, tmp4->f_30);
                if (tmp == GT_LOAD_P(void, tmp4->f_34)) {
                    r8u_call_0038603c((void *)(((u8 *)tmp4)+ 0x2c),tmp,value4);
                }  else {
                    tmp2 = 0;
                    if (tmp != 0) {
                        r8u_call_00257a78(tmp,value4);
                        tmp2 = GT_LOAD_P(void, tmp4->f_30);
                    }
                    GT_STORE_P(tmp4->f_30 , (void *)(((u8 *)tmp2)+ 4));
                }
                tmp6 = tmp6 + 1;
                value4 = value4 + 4;
            }  while (value3 != tmp6);
        }
        r8u_call_002579ec(ptr);
        r8u_call_002579ec(&tmp5);
        r8u_call_002579ec(&tmp4);
    }
    return;
}