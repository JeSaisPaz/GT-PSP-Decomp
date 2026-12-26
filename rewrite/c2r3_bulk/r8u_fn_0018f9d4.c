/* GT PSP EBOOT 0x0018f9d4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_001622f8(u32 p0, u32 p1);
extern void r8u_call_001623bc(u32 p0, u32 p1);
extern u32 r8u_call_00164a38(u32 p0);
extern void r8u_call_001667b0(u32 p0, u32 p1);
extern void r8u_call_00265b3c(void * p0, void * p1);
extern void r8u_call_00265d68(void * p0);
extern void * r8u_call_00277cc0(u32 p0);
extern u8 r8u_data_004a0140[];
extern u8 r8u_data_004a0148[];
extern u8 r8u_data_004a0154[];

void r8u_fn_0018f9d4(R8uV0018f9d4_0 * value, s32 value2)
{
    s32 tmp = 0;
    R8uV0018f9d4_1 * ptr = 0;
    s32 tmp2 = 0;
    s32 tmp3 = 0;
    s32 tmp4 = 0;
    s32 ptr2[2];

    value->f_138 = 0;
    value->f_13c = 0;
    value->f_140 = 0;
    r8u_call_00265b3c(&tmp3,r8u_data_004a0140);
    r8u_call_00265b3c(&tmp4,r8u_data_004a0148);
    r8u_call_00265b3c(ptr2,r8u_data_004a0154);
    tmp2 = value->f_f4;
    if (tmp2 == 0) {
        tmp2 = value->f_138;
    }  else {
        do {
            if (tmp2 != value2) {
                if (value->f_138 == 0) {
                    ptr = (void *)r8u_call_00277cc0(tmp2);
                    if (ptr->f_0 == tmp3) {
                        value->f_138 = tmp2;
                        goto label_0018fabc;
                    }
                    tmp = value->f_13c;
                }  else {
                    tmp = value->f_13c;
                }
                if (tmp == 0) {
                    ptr = (void *)r8u_call_00277cc0(tmp2);
                    if (ptr->f_0 == tmp4) {
                        value->f_13c = tmp2;
                        goto label_0018fabc;
                    }
                    tmp = value->f_140;
                }  else {
                    tmp = value->f_140;
                }
                if ((tmp == 0) && (ptr = (void *)r8u_call_00277cc0(tmp2), ptr->f_0 == ptr2[0])) {
                    value->f_140 = tmp2;
                }
            }
            label_0018fabc: tmp2 = r8u_call_00164a38(tmp2);
        }  while (tmp2 != 0);
        tmp2 = value->f_138;
    }
    if (tmp2 != 0) {
        r8u_call_001667b0(tmp2,1);
        if (value->f_120 == 0) {
            r8u_call_001623bc(value->f_138,1);
        }  else {
            r8u_call_001622f8(value->f_138,1);
        }
    }
    r8u_call_00265d68(ptr2);
    r8u_call_00265d68(&tmp4);
    r8u_call_00265d68(&tmp3);
    return;
}