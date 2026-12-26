/* GT PSP EBOOT 0x0018c190 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00190f90(void);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_00383108(void * p0, void * p1, void * p2);
extern void r8u_call_003838e8(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0038450c(void * p0, void * p1, void * p2);
extern u8 r8u_code_0018c5cc[];
extern u8 r8u_data_0049fcb8[];
extern u8 r8u_data_0049fd1c[];
extern u8 r8u_data_0049fd24[];
extern u8 r8u_data_0049fd2c[];
extern u8 r8u_data_0049fd34[];
extern u8 r8u_data_0049fd3c[];
extern u8 r8u_data_0049fd44[];
extern u8 r8u_data_0049fd4c[];
extern u8 r8u_data_0049fd5c[];
extern u8 r8u_data_0049fd70[];
extern u8 r8u_data_0049fd84[];
extern u8 r8u_data_0049fd90[];
extern u8 r8u_data_0049fd9c[];
extern u8 r8u_data_0049fda8[];
extern u8 r8u_data_0049fdb0[];
extern u8 r8u_data_0049fdb8[];
extern u8 r8u_data_0049fdc0[];
extern u8 r8u_data_0049fdd4[];
extern u8 r8u_data_0049fde8[];
extern u8 r8u_data_0049fdf8[];
extern u8 r8u_data_0049fe08[];
extern u8 r8u_data_0049fe10[];
extern u8 r8u_data_0049fe18[];
extern u8 r8u_data_0049fe28[];
extern u8 r8u_data_0049fe38[];
extern u8 r8u_data_0049fe48[];
extern u8 r8u_data_0049fe58[];
extern u8 r8u_data_0049fe68[];
extern u8 r8u_data_0049fe78[];
extern u8 r8u_data_0049fe84[];
extern u8 r8u_data_0049fe94[];
extern u8 r8u_data_0049fea0[];
extern u8 r8u_data_004f2f14[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_fnaddr_0018a210[];
extern u8 r8u_fnaddr_0018a2f4[];
extern u8 r8u_fnaddr_0018a358[];
extern u8 r8u_fnaddr_0018a41c[];
extern u8 r8u_fnaddr_0018a480[];
extern u8 r8u_fnaddr_0018a594[];
extern u8 r8u_fnaddr_0018a6a4[];
extern u8 r8u_fnaddr_0018a7b0[];
extern u8 r8u_fnaddr_0018a8b8[];
extern u8 r8u_fnaddr_0018a9c0[];
extern u8 r8u_fnaddr_0018aac8[];
extern u8 r8u_fnaddr_0018abd0[];
extern u8 r8u_fnaddr_0018accc[];
extern u8 r8u_fnaddr_0018adc8[];
extern u8 r8u_fnaddr_0018af54[];
extern u8 r8u_fnaddr_0018b064[];
extern u8 r8u_fnaddr_0018b168[];
extern u8 r8u_fnaddr_0018b26c[];
extern u8 r8u_fnaddr_0018b360[];
extern u8 r8u_fnaddr_0018b454[];
extern u8 r8u_fnaddr_0018b54c[];
extern u8 r8u_fnaddr_0018b644[];
extern u8 r8u_fnaddr_0018b738[];
extern u8 r8u_fnaddr_0018b85c[];
extern u8 r8u_fnaddr_0018b95c[];
extern u8 r8u_fnaddr_0018ba50[];
extern u8 r8u_fnaddr_0018bb74[];
extern u8 r8u_fnaddr_0018bc74[];
extern u8 r8u_fnaddr_0018bd68[];
extern u8 r8u_fnaddr_0018be70[];
extern u8 r8u_fnaddr_0018c144[];
extern u8 r8u_fnaddr_0018d0cc[];

void r8u_fn_0018c190(R8uV0018c190_0 * self)
{
    s32 tmp = 0;
    u8 * ptr = 0;
    u8 tmp2 = 0;
    u8 ptr2[3];
    GT_PTR32(void) ptr3[3];

    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV0018c190_1, self->f_0)->f_108);
    r8u_call_00381eb8(ptr3,r8u_data_0049fcb8,ptr2);
    r8u_vcfn_0018c190_1(ptr, self, ptr3);
    if (((void *)(GT_LOAD_P(void, ptr3[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804(GT_LOAD_P(void, ptr3[0]) + -4,0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr3[0]) + -0xc),&tmp2);
    }
    tmp = r8u_call_00190f90();
    if (tmp != 0) {
        r8u_call_00257a08(tmp);
    }
    if (self->f_38 != 0) {
        r8u_call_00257930(self->f_38);
    }
    self->f_38 = tmp;
    r8u_call_0038450c(self,r8u_data_004f2f14,r8u_fnaddr_0018d0cc);
    r8u_call_00383108(self,r8u_data_0049fd1c,r8u_fnaddr_0018c144);
    r8u_call_00383108(self,r8u_data_0049fd24,r8u_fnaddr_0018a358);
    r8u_call_003838e8(self,r8u_data_0049fd2c,r8u_fnaddr_0018a41c,r8u_fnaddr_0018a2f4);
    r8u_call_003838e8(self,r8u_data_0049fd34,r8u_fnaddr_0018a480,r8u_fnaddr_0018a480);
    r8u_call_003838e8(self,r8u_data_0049fd3c,r8u_fnaddr_0018a594,r8u_fnaddr_0018a594);
    r8u_call_003838e8(self,r8u_data_0049fd44,r8u_code_0018c5cc,r8u_code_0018c5cc);
    r8u_call_003838e8(self,r8u_data_0049fd4c,r8u_fnaddr_0018a6a4, r8u_fnaddr_0018a6a4);
    r8u_call_003838e8(self,r8u_data_0049fd5c,r8u_fnaddr_0018a7b0, r8u_fnaddr_0018a7b0);
    r8u_call_003838e8(self,r8u_data_0049fd70,r8u_fnaddr_0018a8b8, r8u_fnaddr_0018a8b8);
    r8u_call_003838e8(self,r8u_data_0049fd84,r8u_fnaddr_0018a9c0, r8u_fnaddr_0018a9c0);
    r8u_call_003838e8(self,r8u_data_0049fd90,r8u_fnaddr_0018aac8, r8u_fnaddr_0018aac8);
    r8u_call_003838e8(self,r8u_data_0049fd9c,r8u_fnaddr_0018abd0, r8u_fnaddr_0018abd0);
    r8u_call_003838e8(self,r8u_data_0049fda8,r8u_fnaddr_0018accc,r8u_fnaddr_0018accc) ;
    r8u_call_003838e8(self,r8u_data_0049fdb0,r8u_fnaddr_0018adc8,r8u_fnaddr_0018adc8);
    r8u_call_003838e8(self,r8u_data_0049fdb8,r8u_fnaddr_0018af54,r8u_fnaddr_0018af54);
    r8u_call_003838e8(self,r8u_data_0049fdc0,r8u_fnaddr_0018b064, r8u_fnaddr_0018b064);
    r8u_call_003838e8(self,r8u_data_0049fdd4,r8u_fnaddr_0018b168, r8u_fnaddr_0018b168);
    r8u_call_003838e8(self,r8u_data_0049fde8,r8u_fnaddr_0018b26c, r8u_fnaddr_0018b26c);
    r8u_call_003838e8(self,r8u_data_0049fdf8,r8u_fnaddr_0018b360, r8u_fnaddr_0018b360);
    r8u_call_003838e8(self,r8u_data_0049fe08,r8u_fnaddr_0018b454,r8u_fnaddr_0018b454) ;
    r8u_call_003838e8(self,r8u_data_0049fe10,r8u_fnaddr_0018b54c,r8u_fnaddr_0018b54c) ;
    r8u_call_003838e8(self,r8u_data_0049fe18,r8u_fnaddr_0018b644, r8u_fnaddr_0018b644);
    r8u_call_003838e8(self,r8u_data_0049fe28,r8u_fnaddr_0018b738, r8u_fnaddr_0018b738);
    r8u_call_003838e8(self,r8u_data_0049fe38,r8u_fnaddr_0018b85c, r8u_fnaddr_0018b85c);
    r8u_call_003838e8(self,r8u_data_0049fe48,r8u_fnaddr_0018b95c, r8u_fnaddr_0018b95c);
    r8u_call_003838e8(self,r8u_data_0049fe58,r8u_fnaddr_0018ba50, r8u_fnaddr_0018ba50);
    r8u_call_003838e8(self,r8u_data_0049fe68,r8u_fnaddr_0018bb74, r8u_fnaddr_0018bb74);
    r8u_call_003838e8(self,r8u_data_0049fe78,r8u_fnaddr_0018bc74, r8u_fnaddr_0018bc74);
    r8u_call_003838e8(self,r8u_data_0049fe84,r8u_fnaddr_0018bd68, r8u_fnaddr_0018bd68);
    r8u_call_003838e8(self,r8u_data_0049fe94,r8u_fnaddr_0018be70,r8u_fnaddr_0018be70 );
    r8u_call_00383108(self,r8u_data_0049fea0,r8u_fnaddr_0018a210);
    return;
}