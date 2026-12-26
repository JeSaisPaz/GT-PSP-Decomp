/* GT PSP EBOOT 0x00195cb4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_00164a38(u32 p0);
extern void r8u_call_00165160(void * p0);
extern u32 r8u_call_00190f90(void);
extern void r8u_call_001912f4(u32 p0, u32 p1);
extern void r8u_call_00195898(void * p0, u32 p1);
extern void r8u_call_0020ae4c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00265b3c(void * p0, void * p1);
extern void r8u_call_00265d68(void * p0);
extern u32 r8u_call_00272f20(u32 p0, u32 p1);
extern void * r8u_call_00277cc0(u32 p0);
extern u32 r8u_call_00277fd0(u32 p0, void * p1, void * p2);
extern u8 r8u_data_004a05a4[];
extern u8 r8u_data_004a05b0[];
extern u8 r8u_data_004a05b8[];
extern u8 r8u_data_004a05c4[];

void r8u_fn_00195cb4(R8uV00195cb4_0 * value, s32 value2)
{
    s32 tmp = 0;
    R8uV00195cb4_1 * ptr = 0;
    u32 tmp2 = 0;
    s32 tmp3 = 0;
    u8 ptr2[4];
    s32 tmp4 = 0;
    s32 tmp5 = 0;
    s32 tmp6 = 0;
    s32 tmp7 = 0;
    s32 ptr3[3];

    value->f_124 = 0;
    value->f_128 = 0;
    value->f_12c = 0;
    value->f_134 = 0;
    value->f_130 = 0;
    r8u_call_00265b3c(&tmp4,r8u_data_004a05a4);
    r8u_call_00265b3c(&tmp5,r8u_data_004a05b0);
    r8u_call_00265b3c(&tmp6,r8u_data_004a05b8);
    r8u_call_00265b3c(&tmp7,r8u_data_004a05c4);
    tmp3 = value->f_f4;
    do {
        if (tmp3 == 0) {
            if (value->f_124 != 0) {
                r8u_call_0020ae4c(ptr3);
                r8u_call_001912f4(value->f_124,ptr3[0]);
                r8u_call_00195898(value,ptr3[0]);
                r8u_call_002579ec(ptr3);
            }
            r8u_call_00265d68(&tmp7);
            r8u_call_00265d68(&tmp6);
            r8u_call_00265d68(&tmp5);
            r8u_call_00265d68(&tmp4);
            return;
        }
        if (tmp3 != value2) {
            if (value->f_128 == 0) {
                ptr = (void *)r8u_call_00277cc0(tmp3);
                if (ptr->f_0 == tmp4) {
                    value->f_128 = tmp3;
                    value->f_12c = 0;
                    r8u_call_00165160(ptr3);
                    tmp2 = value->f_128;
                    r8u_call_00265b3c(ptr2,r8u_data_004a05b0);
                    r8u_call_00277fd0(tmp2,ptr3,ptr2);
                    r8u_call_00265d68(ptr2);
                    if (ptr3[0] != 0) {
                        value->f_12c = ptr3[0];
                    }
                    r8u_call_002579ec(ptr3);
                    goto label_00195e74;
                }
                tmp = value->f_12c;
            }  else {
                tmp = value->f_12c;
            }
            if (tmp == 0) {
                ptr = (void *)r8u_call_00277cc0(tmp3);
                if (ptr->f_0 == tmp5) {
                    value->f_12c = tmp3;
                    goto label_00195e74;
                }
                tmp = value->f_134;
            }  else {
                tmp = value->f_134;
            }
            if (tmp == 0) {
                ptr = (void *)r8u_call_00277cc0(tmp3);
                if (ptr->f_0 == tmp6) {
                    value->f_134 = tmp3;
                    goto label_00195e74;
                }
                tmp = value->f_130;
            }  else {
                tmp = value->f_130;
            }
            if (tmp == 0) {
                ptr = (void *)r8u_call_00277cc0(tmp3);
                if (ptr->f_0 == tmp7) {
                    value->f_130 = tmp3;
                    goto label_00195e74;
                }
                tmp = value->f_124;
            }  else {
                tmp = value->f_124;
            }
            if (tmp == 0) {
                tmp2 = r8u_call_00190f90();
                tmp = r8u_call_00272f20(tmp3,tmp2);
                if (tmp != 0) {
                    value->f_124 = tmp3;
                }
            }
        }
        label_00195e74: tmp3 = r8u_call_00164a38(tmp3);
    }  while( 1 );
}