/* GT PSP EBOOT 0x001a02e8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_002090cc(void * p0, void * p1);
extern void * r8u_call_003815e0(void * p0, void * p1);

void r8u_fn_001a02e8(R8uV001a02e8_0 * value, R8uV001a02e8_0 * value2)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    u32 tmp7 = 0;
    u32 tmp8 = 0;
    u32 tmp9 = 0;
    u32 tmp10 = 0;

    r8u_call_002090cc(value, value2);
    if (value2 != 0) {
        tmp9 = value2->f_120;
        value->f_124 = value2->f_124;
        value->f_120 = tmp9;
        r8u_call_003815e0((void *)(((u8 *)value)+ 0x128),(void *)(((u8 *)value2)+ 0x128));
        r8u_call_003815e0((void *)(((u8 *)value)+ 300),(void *)(((u8 *)value2)+ 300));
        r8u_call_003815e0((void *)(((u8 *)value)+ 0x130),(void *)(((u8 *)value2)+ 0x130));
        tmp10 = value->f_138;
        value->f_134 = value2->f_134;
        tmp =( value2->f_138) & 1;
        value->f_138 =(tmp10 & 0xfffffffe)| tmp;
        tmp2 =( value2->f_138) & 2;
        value->f_138 =(tmp10 & 0xfffffffc)| tmp | tmp2;
        tmp3 =( value2->f_138) & 4;
        value->f_138 =(tmp10 & 0xfffffff8)| tmp | tmp2 | tmp3;
        tmp4 =( value2->f_138) & 8;
        value->f_138 =(tmp10 & 0xfffffff0)| tmp | tmp2 | tmp3 | tmp4;
        tmp5 =( value2->f_138) & 0x10;
        value->f_138 =(tmp10 & 0xffffffe0)| tmp | tmp2 | tmp3 | tmp4 | tmp5;
        tmp6 =( value2->f_138) & 0x20;
        value->f_138 =(tmp10 & 0xffffffc0)| tmp | tmp2 | tmp3 | tmp4 | tmp5 | tmp6 ;
        tmp7 =( value2->f_138) & 0x40;
        value->f_138 =(tmp10 & 0xffffff80)| tmp | tmp2 | tmp3 | tmp4 | tmp5 | tmp6 | tmp7;
        tmp8 =( value2->f_138) & 0x80;
        value->f_138 =(tmp10 & 0xffffff00)| tmp | tmp2 | tmp3 | tmp4 | tmp5 | tmp6 | tmp7 | tmp8;
        value->f_138 =(tmp10 & 0xfffffe00)|(tmp |(tmp2 |(tmp3 |(tmp4 |(tmp5 |(tmp6 |(tmp7 |(tmp8 |(( value2->f_138) & 0x100)))))))));
    }
    return;
}