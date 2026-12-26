/* GT PSP EBOOT 0x0019a370 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_0019e4e4(void);
extern void r8u_call_00257930(u32 p0);
extern void r8u_call_00257a08(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_00383108(void * p0, void * p1, void * p2);
extern void r8u_call_003838e8(void * p0, void * p1, void * p2, void * p3);
extern void r8u_call_0038450c(void * p0, void * p1, void * p2);
extern void r8u_call_0038951c(void * p0, void * p1, void * p2, u32 p3);
extern void r8u_call_003f04d0(void * p0, void * p1, void * p2, void * p3);
extern u32 r8u_scalar_004884d8;
extern u32 r8u_scalar_004884e0;
extern u8 r8u_code_0019a668[];
extern u8 r8u_data_004a08ac[];
extern u8 r8u_data_004a08b8[];
extern u8 r8u_data_004a08dc[];
extern u8 r8u_data_004a08e4[];
extern u8 r8u_data_004a08e8[];
extern u8 r8u_data_004a08ec[];
extern u8 r8u_data_004a08f4[];
extern u8 r8u_data_004a0950[];
extern u8 r8u_data_004a096c[];
extern u8 r8u_data_004a0978[];
extern u8 r8u_data_004a0988[];
extern u8 r8u_data_004a0990[];
extern u8 r8u_data_004a09a0[];
extern u8 r8u_data_004a09ac[];
extern u8 r8u_data_004a09b8[];
extern u8 r8u_data_004a09c0[];
extern u8 r8u_data_004a09c8[];
extern u8 r8u_data_004a09d4[];
extern u8 r8u_data_004a09e0[];
extern u8 r8u_data_004f2f14[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_fnaddr_00199da0[];
extern u8 r8u_fnaddr_00199e64[];
extern u8 r8u_fnaddr_0019a6a8[];
extern u8 r8u_fnaddr_0019a7a8[];
extern u8 r8u_fnaddr_0019a8a8[];
extern u8 r8u_fnaddr_0019a9a8[];
extern u8 r8u_fnaddr_0019ab14[];
extern u8 r8u_fnaddr_0019ac14[];
extern u8 r8u_fnaddr_0019ad14[];
extern u8 r8u_fnaddr_0019ae14[];
extern u8 r8u_fnaddr_0019af08[];
extern u8 r8u_fnaddr_0019affc[];
extern u8 r8u_fnaddr_0019b2d4[];
extern u8 r8u_fnaddr_0019b3d4[];
extern u8 r8u_fnaddr_0019b4c8[];
extern u8 r8u_fnaddr_0019b5cc[];
extern u8 r8u_fnaddr_0019bce8[];
extern GT_PTR32(void) r8u_ptr_004884d4;
extern GT_PTR32(void) r8u_ptr_004884dc;

void r8u_fn_0019a370(R8uV0019a370_0 * self)
{
    s32 tmp = 0;
    u8 * ptr = 0;
    u8 tmp2 = 0;
    u8 ptr2[3];
    void * tmp3 = 0;
    u8 * ptr3 = 0;
    u32 tmp4 = 0;
    u8 * ptr4 = 0;
    u32 tmp5 = 0;

    (void)tmp4;
    (void)tmp5;

    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV0019a370_1, self->f_0)->f_108);
    r8u_call_00381eb8(&tmp3,r8u_data_004a096c,ptr2);
    r8u_vcfn_0019a370_1(ptr, self, &tmp3);
    if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),&tmp2);
    }
    tmp = r8u_call_0019e4e4();
    if (tmp != 0) {
        r8u_call_00257a08(tmp);
    }
    if (self->f_38 != 0) {
        r8u_call_00257930(self->f_38);
    }
    self->f_38 = tmp;
    r8u_call_0038450c(self,r8u_data_004f2f14,r8u_code_0019a668);
    r8u_call_003838e8(self,r8u_data_004a08b8,r8u_fnaddr_0019a6a8, r8u_fnaddr_0019a6a8);
    r8u_call_003838e8(self,r8u_data_004a08dc,r8u_fnaddr_0019a7a8,r8u_fnaddr_0019a7a8);
    r8u_call_003838e8(self,r8u_data_004a0978,r8u_fnaddr_0019a8a8,r8u_fnaddr_0019a8a8) ;
    r8u_call_003838e8(self,r8u_data_004a0988,r8u_fnaddr_0019a9a8,r8u_fnaddr_0019a9a8);
    r8u_call_003838e8(self,r8u_data_004a0990,r8u_fnaddr_0019ab14,r8u_fnaddr_0019ab14);
    r8u_call_003838e8(self,r8u_data_004a08e4,r8u_fnaddr_0019ac14,r8u_fnaddr_0019ac14);
    r8u_call_003838e8(self,r8u_data_004a08e8,r8u_fnaddr_0019ad14,r8u_fnaddr_0019ad14);
    r8u_call_003838e8(self,r8u_data_004a09a0,r8u_fnaddr_0019ae14,r8u_fnaddr_0019ae14);
    r8u_call_003838e8(self,r8u_data_004a09ac,r8u_fnaddr_0019af08,r8u_fnaddr_0019af08);
    r8u_call_003838e8(self,r8u_data_004a09b8,r8u_fnaddr_0019affc,r8u_fnaddr_0019affc);
    r8u_call_003838e8(self,r8u_data_004a08ec,r8u_fnaddr_0019b2d4,r8u_fnaddr_0019b2d4);
    r8u_call_003838e8(self,r8u_data_004a08f4,r8u_fnaddr_0019b3d4,r8u_fnaddr_0019b3d4);
    r8u_call_003838e8(self,r8u_data_004a0950,r8u_fnaddr_0019b4c8,r8u_fnaddr_0019b4c8);
    r8u_call_0038951c(self,r8u_data_004a09c0,r8u_fnaddr_0019b5cc,0);
    ptr4 = GT_LOAD_P(void, r8u_ptr_004884dc);
    tmp5 = r8u_scalar_004884e0;
    ptr3 = GT_LOAD_P(void, r8u_ptr_004884d4);
    tmp4 = r8u_scalar_004884d8;
    r8u_call_003f04d0(self,r8u_data_004a08ac,&ptr4,&ptr3);
    r8u_call_00383108(self,r8u_data_004a09c8,r8u_fnaddr_00199e64);
    r8u_call_00383108(self,r8u_data_004a09d4,r8u_fnaddr_00199da0);
    r8u_call_00383108(self,r8u_data_004a09e0,r8u_fnaddr_0019bce8);
    return;
}