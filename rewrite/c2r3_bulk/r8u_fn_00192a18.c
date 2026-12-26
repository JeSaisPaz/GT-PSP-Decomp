/* GT PSP EBOOT 0x00192a18 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_00346560(float p0, void * p1);
extern void r8u_call_00346c0c(void * p0, void * p1, void * p2);

void * r8u_fn_00192a18(float value, R8uV00192a18_0 * other, R8uV00192a18_1 * third)
{
    float tmp = 0;
    u32 point1[2] = { 0 };
    u32 point2[2] = { 0 };
    u32 point3[2] = { 0 };
    u32 point4[2] = { 0 };
    u32 point5[2] = { 0 };
    u32 point6[2] = { 0 };
    u32 point7[2] = { 0 };
    u32 point8[2] = { 0 };
    u32 point9[2] = { 0 };
    u32 point10[2] = { 0 };
    u32 point11[2] = { 0 };
    u32 point12[2] = { 0 };
    u32 point13[2] = { 0 };
    u32 point14[2] = { 0 };
    u32 point15[2] = { 0 };
    u32 point16[2] = { 0 };
    u32 point17[2] = { 0 };


    tmp = 1.0f - value;
    point12[0] = third->f_0;
    point12[1] = third->f_4;
    r8u_call_00346560(tmp,point12);
    point11[1] = third->f_c;
    point11[0] = third->f_8;
    r8u_call_00346560(value,point11);
    point13[0] = point12[0];
    point13[1] = point12[1];
    r8u_call_00346c0c(point13,point13,point11);
    point10[1] = third->f_c;
    point10[0] = third->f_8;
    r8u_call_00346560(tmp,point10);
    point9[0] = third->f_10;
    point9[1] = third->f_14;
    r8u_call_00346560(value,point9);
    point14[0] = point10[0];
    point14[1] = point10[1];
    r8u_call_00346c0c(point14,point14,point9);
    point8[1] = third->f_14;
    point8[0] = third->f_10;
    r8u_call_00346560(tmp,point8);
    point7[1] = third->f_1c;
    point7[0] = third->f_18;
    r8u_call_00346560(value,point7);
    point15[0] = point8[0];
    point15[1] = point8[1];
    r8u_call_00346c0c(point15,point15,point7);
    point6[0] = point13[0];
    point6[1] = point13[1];
    r8u_call_00346560(tmp,point6);
    point5[0] = point14[0];
    point5[1] = point14[1];
    r8u_call_00346560(value,point5);
    point16[0] = point6[0];
    point16[1] = point6[1];
    r8u_call_00346c0c(point16,point16,point5);
    point4[0] = point14[0];
    point4[1] = point14[1];
    r8u_call_00346560(tmp,point4);
    point3[0] = point15[0];
    point3[1] = point15[1];
    r8u_call_00346560(value,point3);
    point17[0] = point4[0];
    point17[1] = point4[1];
    r8u_call_00346c0c(point17,point17,point3);
    point2[0] = point16[0];
    point2[1] = point16[1];
    r8u_call_00346560(tmp,point2);
    point1[0] = point17[0];
    point1[1] = point17[1];
    r8u_call_00346560(value,point1);
    other->f_0 = point2[0];
    other->f_4 = point2[1];
    r8u_call_00346c0c(other,other,point1);
    return other;
}