/* GT PSP EBOOT 0x001aa690 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0019f54c(void * p0, void * p1);
extern u32 r8u_call_001af688(void * p0, void * p1, void * p2);
extern u32 r8u_call_001b0754(void * p0, void * p1, u32 p2);
extern void r8u_call_001b73a8(void * p0, void * p1);
extern void * r8u_call_001b9608(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, void * p1);
extern void r8u_call_00257b7c(void * p0);
extern u32 r8u_call_00267f80(void * p0);
extern void r8u_call_00268410(void * p0, void * p1);
extern void r8u_call_002692d4(void * p0, void * p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_0048874c[];
extern u8 r8u_data_004a10bc[];
extern u8 r8u_data_004a1170[];
extern u8 r8u_data_004a117c[];
extern u8 r8u_data_004a1184[];
extern u8 r8u_data_00570fd0[];

void r8u_fn_001aa690(s32 * self, u32 value2, s32 value3, R8uV001aa690_1 * value4)
{
    R8uV001aa690_0 * tmp = 0;
    void * tmp2 = 0;
    u32 tmp3 = 0;
    s32 tmp4 = 0;
    R8uV001aa690_3 * ptr = 0;
    u8 tmp5 = 0;
    u8 tmp6 = 0;
    u8 tmp7 = 0;
    u8 tmp8 = 0;
    u8 tmp9 = 0;
    u8 tmp10 = 0;
    u8 tmp11 = 0;
    u8 tmp12 = 0;
    u8 tmp13 = 0;
    u8 tmp14 = 0;
    u8 tmp15 = 0;
    u8 tmp16 = 0;
    u8 tmp17 = 0;
    u8 ptr2[3];
    void * tmp18 = 0;
    void * tmp19 = 0;
    void * tmp20 = 0;
    void * tmp21 = 0;
    void * tmp22 = 0;
    void * tmp23 = 0;
    void * tmp24 = 0;
    void * tmp25 = 0;
    void * tmp26 = 0;
    void * tmp27 = 0;
    void * tmp28 = 0;
    void * tmp29 = 0;
    GT_PTR32(void) ptr3[4];
    s32 tmp30 = 0;

    (void)value2;

    if (value3 == 2) {
        r8u_call_0019f54c(ptr3,value4);
        if (GT_LOAD_P(R8uV001aa690_3, value4->f_4) == 0) {
            r8u_call_00381eb8(&tmp27,r8u_data_0048874c,ptr2);
            r8u_call_002692d4(&tmp28,&tmp27);
            if (self != (void *)&tmp28) {
                r8u_call_00257ad8(self,tmp28);
            }
            r8u_call_002579ec(&tmp28);
            if (((void *)((void *)(r8u_off((void *)(tmp27), -12))) != (void *)r8u_data_00570fd0) && (tmp30 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp27), -4)),0xffffffff), tmp30 < 1)) {
                r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp27), -12))),&tmp12);
            }
        }  else {
            r8u_call_00268410(&tmp29,(void *)(((u8 *)value4)+ 4));
            tmp30 = r8u_ptr_word(GT_LOAD_P(void, ptr3[0]));
            if (GT_LOAD_P(void, ptr3[0]) == 0) {
                r8u_call_00257b7c(r8u_data_004a1170);
            }
            tmp2 = r8u_call_001b9608(r8u_word_ptr(tmp30));
            tmp = tmp29;
            if (tmp29 == 0) {
                r8u_call_00257b7c(r8u_data_004a117c);
            }
            tmp3 = r8u_call_00267f80(tmp);
            tmp30 = r8u_call_001b0754(tmp2,GT_LOAD_P(void, ptr3[0]),tmp3);
            if (tmp30 == 0) {
                if (self != (void *)&tmp29) {
                    r8u_call_00257ad8(self,tmp29);
                }
            }  else {
                r8u_call_00381eb8(&tmp25,r8u_word_ptr(tmp30),&tmp17);
                r8u_call_002692d4(&tmp26,&tmp25);
                if (self != (void *)&tmp26) {
                    r8u_call_00257ad8(self,tmp26);
                }
                r8u_call_002579ec(&tmp26);
                if (((void *)((void *)(r8u_off((void *)(tmp25), -12))) != (void *)r8u_data_00570fd0) && (tmp30 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp25), -4)),0xffffffff), tmp30 < 1)) {
                    r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp25), -12))),&tmp11);
                }
            }
            r8u_call_002579ec(&tmp29);
        }
        r8u_call_002579ec(ptr3);
    }  else if (2 < value3) {
        r8u_call_001b73a8(&tmp24,value4);
        if (tmp24 == 0) {
            r8u_call_00257b7c(r8u_data_004a1184);
        }
        tmp2 = r8u_call_001b9608(tmp24);
        r8u_call_002579ec(&tmp24);
        ptr = GT_LOAD_P(R8uV001aa690_3, value4->f_4);
        if (ptr == 0)
        {
            r8u_call_00257b7c(r8u_data_004a10bc);
        }
        tmp = GT_LOAD_P(void, ((GT_PTR32(void) *) (ptr))[0]);
        r8u_vcfn_001aa690_1(GT_LOAD_P(void, tmp->f_c), &tmp29, ptr);
        if (GT_LOAD_P(R8uV001aa690_3, value4->f_8) == 0) {
            r8u_call_00381eb8(&tmp22,r8u_data_0048874c,&tmp16);
            r8u_call_002692d4(&tmp23,&tmp22);
            if (self != (void *)&tmp23) {
                r8u_call_00257ad8(self,tmp23);
            }
            r8u_call_002579ec(&tmp23);
            if (((void *)((void *)(r8u_off((void *)(tmp22), -12))) != (void *)r8u_data_00570fd0) && (tmp30 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp22), -4)),0xffffffff), tmp30 < 1)) {
                r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp22), -12))),&tmp10);
            }
        }  else {
            /* a1 = the f_8 object itself, as in the first call */
            r8u_vcfn_001aa690_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001aa690_0, GT_LOAD_P(R8uV001aa690_3, value4->f_8)->f_0)->f_c), ptr3, GT_LOAD_P(R8uV001aa690_3, value4->f_8));
            r8u_call_00381eb8(&tmp21,tmp29,&tmp15);
            r8u_call_00381eb8(&tmp20,GT_LOAD_P(void, ptr3[0]),&tmp14);
            tmp30 = r8u_call_001af688(tmp2,&tmp21,&tmp20);
            if (((void *)((void *)(r8u_off((void *)(tmp20), -12))) != (void *)r8u_data_00570fd0) && (tmp4 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp20), -4)),0xffffffff), tmp4 < 1)) {
                r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp20), -12))),&tmp9);
            }
            if (((void *)((void *)(r8u_off((void *)(tmp21), -12))) != (void *)r8u_data_00570fd0) && (tmp4 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp21), -4)),0xffffffff), tmp4 < 1)) {
                r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp21), -12))),&tmp8);
            }
            if (tmp30 == 0) {
                if ((void *)((void *)(((u8 *)value4)+ 8)) != self) {
                    r8u_call_00257ad8(self,GT_LOAD_P(R8uV001aa690_3, value4->f_8));
                }
            }  else {
                r8u_call_00381eb8(&tmp18,r8u_word_ptr(tmp30),&tmp13);
                r8u_call_002692d4(&tmp19,&tmp18);
                if (self != (void *)&tmp19) {
                    r8u_call_00257ad8(self,tmp19);
                }
                r8u_call_002579ec(&tmp19);
                if (((void *)((void *)(r8u_off((void *)(tmp18), -12))) != (void *)r8u_data_00570fd0) && (tmp30 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp18), -4)),0xffffffff), tmp30 < 1)) {
                    r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp18), -12))),&tmp7);
                }
            }
            if (((void *)(GT_LOAD_P(void, ptr3[0]) + -0xc) != (void *)r8u_data_00570fd0) && (tmp30 = r8u_call_0035c804(GT_LOAD_P(void, ptr3[0]) + -4,0xffffffff), tmp30 < 1)) {
                r8u_call_0038142c((void *)(GT_LOAD_P(void, ptr3[0]) + -0xc),&tmp6);
            }
        }
        if (((void *)((void *)(r8u_off((void *)(tmp29), -12))) != (void *)r8u_data_00570fd0) && (tmp30 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp29), -4)),0xffffffff), tmp30 < 1)) {
            r8u_call_0038142c((void *)((void *)(r8u_off((void *)(tmp29), -12))),&tmp5);
        }
    }
    return;
}