/* GT PSP EBOOT 0x00197224 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00190488(void);
extern void r8u_call_00257930(void *);
extern void r8u_call_00257a08(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void r8u_call_003ef968(void * p0, void * p1, void * p2, void * p3);
extern u32 r8u_scalar_004883c4;
extern u32 r8u_scalar_004883cc;
extern u32 r8u_scalar_004883d4;
extern u32 r8u_scalar_004883dc;
extern u32 r8u_scalar_004883e4;
extern u32 r8u_scalar_004883ec;
extern u32 r8u_scalar_004883f4;
extern u32 r8u_scalar_004883fc;
extern u32 r8u_scalar_00488404;
extern u32 r8u_scalar_0048840c;
extern u32 r8u_scalar_00488414;
extern u32 r8u_scalar_0048841c;
extern u8 r8u_data_004a0600[];
extern u8 r8u_data_004a0610[];
extern u8 r8u_data_004a0620[];
extern u8 r8u_data_004a0630[];
extern u8 r8u_data_004a06ac[];
extern u8 r8u_data_004a06b8[];
extern u8 r8u_data_004a06c4[];
extern u8 r8u_data_00570fd0[];
extern GT_PTR32(void) r8u_ptr_004883c0;
extern GT_PTR32(void) r8u_ptr_004883c8;
extern GT_PTR32(void) r8u_ptr_004883d0;
extern GT_PTR32(void) r8u_ptr_004883d8;
extern GT_PTR32(void) r8u_ptr_004883e0;
extern GT_PTR32(void) r8u_ptr_004883e8;
extern GT_PTR32(void) r8u_ptr_004883f0;
extern GT_PTR32(void) r8u_ptr_004883f8;
extern GT_PTR32(void) r8u_ptr_00488400;
extern GT_PTR32(void) r8u_ptr_00488408;
extern GT_PTR32(void) r8u_ptr_00488410;
extern GT_PTR32(void) r8u_ptr_00488418;

void r8u_fn_00197224(R8uV00197224_0 * self)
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
    u8 * ptr5 = 0;
    u32 tmp6 = 0;
    u8 * ptr6 = 0;
    u32 tmp7 = 0;
    u8 * ptr7 = 0;
    u32 tmp8 = 0;
    u8 * ptr8 = 0;
    u32 tmp9 = 0;
    u8 * ptr9 = 0;
    u32 tmp10 = 0;
    u8 * ptr10 = 0;
    u32 tmp11 = 0;
    u8 * ptr11 = 0;
    u32 tmp12 = 0;
    u8 * ptr12 = 0;
    u32 tmp13 = 0;
    u8 * ptr13 = 0;
    u32 tmp14 = 0;
    u8 * ptr14 = 0;
    u32 tmp15 = 0;

    (void)tmp4;
    (void)tmp5;
    (void)tmp6;
    (void)tmp7;
    (void)tmp8;
    (void)tmp9;
    (void)tmp10;
    (void)tmp11;
    (void)tmp12;
    (void)tmp13;
    (void)tmp14;
    (void)tmp15;

    ptr = GT_LOAD_P(void, GT_LOAD_P(R8uV00197224_1, self->f_0)->f_108);
    r8u_call_00381eb8(&tmp3,r8u_data_004a06ac,ptr2);
    r8u_vcfn_00197224_1(ptr, self, &tmp3);
    if (((void *)((void *)(r8u_off((void *)(tmp3), -12))) != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp3), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp3), -12))),&tmp2);
    }
    tmp = r8u_call_00190488();
    if (tmp != 0) {
        r8u_call_00257a08(tmp);
    }
    if (self->f_38 != 0) {
        r8u_call_00257930(gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x38))));
    }
    tmp15 = r8u_scalar_0048841c;
    ptr14 = GT_LOAD_P(void, r8u_ptr_00488418);
    tmp14 = r8u_scalar_00488414;
    ptr13 = GT_LOAD_P(void, r8u_ptr_00488410);
    self->f_38 = tmp;
    r8u_call_003ef968(self,r8u_data_004a0600,&ptr14,&ptr13);
    ptr12 = GT_LOAD_P(void, r8u_ptr_00488408);
    tmp13 = r8u_scalar_0048840c;
    ptr11 = GT_LOAD_P(void, r8u_ptr_00488400);
    tmp12 = r8u_scalar_00488404;
    r8u_call_003ef968(self,r8u_data_004a0610,&ptr12,&ptr11);
    ptr10 = GT_LOAD_P(void, r8u_ptr_004883f8);
    tmp11 = r8u_scalar_004883fc;
    ptr9 = GT_LOAD_P(void, r8u_ptr_004883f0);
    tmp10 = r8u_scalar_004883f4;
    r8u_call_003ef968(self,r8u_data_004a0620,&ptr10,&ptr9);
    ptr8 = GT_LOAD_P(void, r8u_ptr_004883e8);
    tmp9 = r8u_scalar_004883ec;
    ptr7 = GT_LOAD_P(void, r8u_ptr_004883e0);
    tmp8 = r8u_scalar_004883e4;
    r8u_call_003ef968(self,r8u_data_004a0630,&ptr8,&ptr7);
    ptr6 = GT_LOAD_P(void, r8u_ptr_004883d8);
    tmp7 = r8u_scalar_004883dc;
    ptr5 = GT_LOAD_P(void, r8u_ptr_004883d0);
    tmp6 = r8u_scalar_004883d4;
    r8u_call_003ef968(self,r8u_data_004a06b8,&ptr6,&ptr5);
    ptr4 = GT_LOAD_P(void, r8u_ptr_004883c8);
    tmp5 = r8u_scalar_004883cc;
    ptr3 = GT_LOAD_P(void, r8u_ptr_004883c0);
    tmp4 = r8u_scalar_004883c4;
    r8u_call_003ef968(self,r8u_data_004a06c4,&ptr4,&ptr3);
    return;
}