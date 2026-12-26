/* GT PSP EBOOT 0x001a41c4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a2ea4(void * p0);
extern void r8u_call_001a2ef0(void * p0, u32 p1);
extern u32 r8u_call_001a2f38(void * p0);
extern void r8u_call_001a2f84(void * p0, u32 p1);
extern void * r8u_call_001a317c(void * p0);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ab8(void * p0, void * p1);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00272aa0(void * p0);
extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u32 r8u_scalar_00000000;
extern u8 r8u_data_004a0f34[];
extern u8 r8u_data_004f0994[];
extern u8 r8u_data_004f2ed8[];

void r8u_fn_001a41c4(R8uV001a41c4_2 * value, u32 value2)
{
    R8uV001a41c4_5 * ptr = 0;
    R8uV001a41c4_1 * tmp = 0;
    s32 tmp2 = 0;
    u32 * ptr2 = 0;
    u32 * ptr3 = 0;
    R8uV001a41c4_5 * ptr4 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;
    u32 tmp7 = 0;
    u32 tmp8 = 0;
    void * tmp9 = 0;
    u32 tmp10 = 0;
    u32 tmp11 = 0;
    u32 tmp12 = 0;
    void * tmp13 = 0;
    u32 tmp14 = 0;
    u32 tmp15 = 0;
    u32 tmp16 = 0;
    void * tmp17 = 0;
    u32 tmp18 = 0;
    u32 tmp19 = 0;
    u32 tmp20 = 0;
    void * tmp21 = 0;
    u32 tmp22 = 0;
    u32 tmp23 = 0;
    u32 tmp24 = 0;
    void * tmp25 = 0;
    u32 tmp26 = 0;
    u32 tmp27 = 0;
    u32 tmp28 = 0;
    u8 ptr5[4];
    void * tmp29 = 0;
    u32 tmp30 = 0;
    u32 ptr6[3];
    s32 tmp31 = 0;

    ptr = (void *)r8u_call_001a317c(value);
    if (ptr == 0) {
        return;
    }
    tmp31 = r8u_call_001a2ea4(value);
    tmp2 = r8u_call_001a2f38(value);
    r8u_call_001a2ef0(value,3);
    r8u_call_001a2f84(value,2);
    if (tmp31 == 0) {
        if (GT_LOAD_P(R8uV001a41c4_5, value->f_2c) == 0) {
            tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_5, value->f_30);
        }  else {
            r8u_call_00272aa0(ptr5);
            ptr3 = (u32 *)&tmp29;
            do {
                ptr2 = (void *)(((u32 *)ptr3)+ 1);
                r8u_call_00272aa0(ptr3);
                ptr3 = ptr2;
            }  while ((void *)ptr6 != ptr2);
            tmp27 = value2;
            r8u_call_00257ab8(&tmp28,&tmp27);
            if ((void *)&tmp29 != (void *)&tmp28) {
                r8u_call_00257ad8(&tmp29,tmp28);
            }
            r8u_call_002579ec(&tmp28);
            tmp25 = value;
            r8u_call_00257ab8(&tmp26,&tmp25);
            if ((void *)&tmp30 != (void *)&tmp26) {
                r8u_call_00257ad8(&tmp30,tmp26);
            }
            r8u_call_002579ec(&tmp26);
            ptr4 = GT_LOAD_P(R8uV001a41c4_5, value->f_2c);
            if (ptr4 == 0) {
                r8u_call_00257b7c(r8u_data_004a0f34);
                tmp31 = r8u_scalar_00000000;
            }  else {
                tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_3, ptr4->f_0);
            }
            r8u_vcfn_001a41c4_1(GT_LOAD_P(void, tmp->f_cc), ptr4, ptr5, 2, &tmp29);
            for (ptr3 = &tmp30;
            r8u_call_002579ec(ptr3), (void *)&tmp29 != ptr3;
            ptr3 = (void *)(((u32 *)ptr3)+ -1)) {
            }
            r8u_call_002579ec(ptr5);
            tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_5, value->f_30);
        }
        if (tmp31 == 0) {
            tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_5, value->f_34);
            goto label_001a45e8;
        }
        r8u_call_00272aa0(ptr5);
        ptr3 = (u32 *)&tmp29;
        do {
            ptr2 = (void *)(((u32 *)ptr3)+ 1);
            r8u_call_00272aa0(ptr3);
            ptr3 = ptr2;
        }  while ((void *)ptr6 != ptr2);
        tmp23 = value2;
        r8u_call_00257ab8(&tmp24,&tmp23);
        if ((void *)&tmp29 != (void *)&tmp24) {
            r8u_call_00257ad8(&tmp29,tmp24);
        }
        r8u_call_002579ec(&tmp24);
        tmp21 = value;
        r8u_call_00257ab8(&tmp22,&tmp21);
        if ((void *)&tmp30 != (void *)&tmp22) {
            r8u_call_00257ad8(&tmp30,tmp22);
        }
        r8u_call_002579ec(&tmp22);
        ptr4 = GT_LOAD_P(R8uV001a41c4_5, value->f_30);
        if (ptr4 == 0) {
            r8u_call_00257b7c(r8u_data_004a0f34);
            tmp31 = r8u_scalar_00000000;
        }  else {
            tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_3, ptr4->f_0);
        }
        r8u_vcfn_001a41c4_2(GT_LOAD_P(void, tmp->f_cc), ptr4, ptr5, 2, &tmp29);
        for (ptr3 = &tmp30;
        r8u_call_002579ec(ptr3), (void *)&tmp29 != ptr3;
        ptr3 = (void *)(((u32 *)ptr3)+ -1)) {
        }
    }  else {
        if (tmp31 != 1) {
            tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_5, value->f_34);
            goto label_001a45e8;
        }
        if (tmp2 == 0) {
            if (GT_LOAD_P(R8uV001a41c4_5, value->f_2c) == 0) {
                tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_5, value->f_30);
            }  else {
                r8u_call_00272aa0(ptr5);
                ptr3 = (u32 *)&tmp29;
                do {
                    ptr2 = (void *)(((u32 *)ptr3)+ 1);
                    r8u_call_00272aa0(ptr3);
                    ptr3 = ptr2;
                }  while ((void *)ptr6 != ptr2);
                tmp19 = value2;
                r8u_call_00257ab8(&tmp20,&tmp19);
                if ((void *)&tmp29 != (void *)&tmp20) {
                    r8u_call_00257ad8(&tmp29,tmp20);
                }
                r8u_call_002579ec(&tmp20);
                tmp17 = value;
                r8u_call_00257ab8(&tmp18,&tmp17);
                if ((void *)&tmp30 != (void *)&tmp18) {
                    r8u_call_00257ad8(&tmp30,tmp18);
                }
                r8u_call_002579ec(&tmp18);
                ptr4 = GT_LOAD_P(R8uV001a41c4_5, value->f_2c);
                if (ptr4 == 0) {
                    r8u_call_00257b7c(r8u_data_004a0f34);
                    tmp31 = r8u_scalar_00000000;
                }  else {
                    tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_3, ptr4->f_0);
                }
                r8u_vcfn_001a41c4_3(GT_LOAD_P(void, tmp->f_cc), ptr4, ptr5, 2, &tmp29);
                for (ptr3 = &tmp30;
                r8u_call_002579ec(ptr3), (void *)&tmp29 != ptr3;
                ptr3 = (void *)(((u32 *)ptr3)+ -1)) {
                }
                r8u_call_002579ec(ptr5);
                tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_5, value->f_30);
            }
        }  else {
            tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_5, value->f_30);
        }
        if (tmp31 == 0) {
            tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_5, value->f_34);
            goto label_001a45e8;
        }
        r8u_call_00272aa0(ptr5);
        ptr3 = (u32 *)&tmp29;
        do {
            ptr2 = (void *)(((u32 *)ptr3)+ 1);
            r8u_call_00272aa0(ptr3);
            ptr3 = ptr2;
        }  while ((void *)ptr6 != ptr2);
        tmp15 = value2;
        r8u_call_00257ab8(&tmp16,&tmp15);
        if ((void *)&tmp29 != (void *)&tmp16) {
            r8u_call_00257ad8(&tmp29,tmp16);
        }
        r8u_call_002579ec(&tmp16);
        tmp13 = value;
        r8u_call_00257ab8(&tmp14,&tmp13);
        if ((void *)&tmp30 != (void *)&tmp14) {
            r8u_call_00257ad8(&tmp30,tmp14);
        }
        r8u_call_002579ec(&tmp14);
        ptr4 = GT_LOAD_P(R8uV001a41c4_5, value->f_30);
        if (ptr4 == 0) {
            r8u_call_00257b7c(r8u_data_004a0f34);
            tmp31 = r8u_scalar_00000000;
        }  else {
            tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_3, ptr4->f_0);
        }
        r8u_vcfn_001a41c4_4(GT_LOAD_P(void, tmp->f_cc), ptr4, ptr5, 2, &tmp29);
        for (ptr3 = &tmp30;
        r8u_call_002579ec(ptr3), (void *)&tmp29 != ptr3;
        ptr3 = (void *)(((u32 *)ptr3)+ -1)) {
        }
    }
    r8u_call_002579ec(ptr5);
    tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_5, value->f_34);
    label_001a45e8: if (tmp != 0) {
        r8u_call_00272aa0(ptr5);
        ptr3 = (u32 *)&tmp29;
        do {
            ptr2 = (void *)(((u32 *)ptr3)+ 1);
            r8u_call_00272aa0(ptr3);
            ptr3 = ptr2;
        }  while ((void *)ptr6 != ptr2);
        tmp11 = value2;
        r8u_call_00257ab8(&tmp12,&tmp11);
        if ((void *)&tmp29 != (void *)&tmp12) {
            r8u_call_00257ad8(&tmp29,tmp12);
        }
        r8u_call_002579ec(&tmp12);
        tmp9 = value;
        r8u_call_00257ab8(&tmp10,&tmp9);
        if ((void *)&tmp30 != (void *)&tmp10) {
            r8u_call_00257ad8(&tmp30,tmp10);
        }
        r8u_call_002579ec(&tmp10);
        ptr4 = GT_LOAD_P(R8uV001a41c4_5, value->f_34);
        if (ptr4 == 0) {
            r8u_call_00257b7c(r8u_data_004a0f34);
            tmp31 = r8u_scalar_00000000;
        }  else {
            tmp = (R8uV001a41c4_1 *)GT_LOAD_P(R8uV001a41c4_3, ptr4->f_0);
        }
        r8u_vcfn_001a41c4_5(GT_LOAD_P(void, tmp->f_cc), ptr4, ptr5, 2, &tmp29);
        for (ptr3 = &tmp30;
        r8u_call_002579ec(ptr3), (void *)&tmp29 != ptr3;
        ptr3 = (void *)(((u32 *)ptr3)+ -1)) {
        }
        r8u_call_002579ec(ptr5);
    }
    r8u_call_003304e0(r8u_data_004f0994);
    if (GT_LOAD_P(void, value->f_20) == 0) {
        ptr4 = GT_LOAD_P(R8uV001a41c4_5, value->f_24);
    }  else {
        r8u_vcfn_001a41c4_6(value->f_0->f_20->f_1b8, value->f_0);
        ptr4 = GT_LOAD_P(R8uV001a41c4_5, value->f_24);
    }
    if (ptr4 != 0) {
        r8u_vcfn_001a41c4_7(GT_LOAD_P(void, GT_LOAD_P(R8uV001a41c4_3, ptr4->f_0)->f_1b8), ptr4);
    }
    r8u_call_00257ab8(&tmp8,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x20)) != (void *)&tmp8) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x20)),tmp8);
    }
    r8u_call_002579ec(&tmp8);
    r8u_call_00257ab8(&tmp7,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x24)) != (void *)&tmp7) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x24)),tmp7);
    }
    r8u_call_002579ec(&tmp7);
    r8u_call_00257ab8(&tmp6,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x28)) != (void *)&tmp6) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x28)),tmp6);
    }
    r8u_call_002579ec(&tmp6);
    r8u_call_00257ab8(&tmp5,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x2c)) != (void *)&tmp5) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x2c)),tmp5);
    }
    r8u_call_002579ec(&tmp5);
    r8u_call_00257ab8(&tmp4,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x30)) != (void *)&tmp4) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x30)),tmp4);
    }
    r8u_call_002579ec(&tmp4);
    r8u_call_00257ab8(&tmp3,r8u_data_004f2ed8);
    if ((void *)((void *)(((u8 *)value)+ 0x34)) != (void *)&tmp3) {
        r8u_call_00257ad8((void *)((void *)(((u8 *)value)+ 0x34)),tmp3);
    }
    r8u_call_002579ec(&tmp3);
    value->f_38 = 3;
    r8u_call_0033057c(r8u_data_004f0994);
    r8u_vcfn_001a41c4_8(GT_LOAD_P(R8uV001a41c4_3, ptr->f_0)->f_164, ptr, value2);
    return;
}