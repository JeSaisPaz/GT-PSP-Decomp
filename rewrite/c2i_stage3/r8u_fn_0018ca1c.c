/* GT PSP EBOOT 0x0018ca1c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001899e8(void * p0, void * p1, u32 p2, u32 p3);
extern u32 r8u_call_00235be0(u32 p0, void * p1, u32 p2);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void * r8u_call_003815e0(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, void * p1, void * p2);
extern void * r8u_call_00385054(void * p0, void * p1);
extern u8 r8u_data_00570fd0[];
extern u8 r8u_data_00570fdc[];

void * r8u_fn_0018ca1c(R8uV0018ca1c_1 * value)
{
    R8uV0018ca1c_0 * tmp = 0;
    s32 tmp2 = 0;
    s8 tmp3 = 0;
    R8uV0018ca1c_2 * ptr = 0;
    s32 tmp4 = 0;
    u32 * ptr2 = 0;
    s32 tmp5 = 0;
    s32 tmp6 = 0;
    u8 tmp7 = 0;
    u8 tmp8 = 0;
    u8 tmp9 = 0;
    u8 tmp10 = 0;
    u8 tmp11 = 0;
    u8 ptr3[3];
    void * tmp12 = 0;
    void * ptr4 = 0;
    void * tmp13 = 0;
    void * ptr5 = 0;
    s32 tmp14 = 0;
    s8 ptr6[260];
    s32 tmp15 = 0;

    tmp = value->f_12c;
    if (tmp != 0) {
        tmp6 = tmp->f_20;
        tmp15 = r8u_call_00235be0(tmp15,ptr6,0x101);
        if (0 < tmp15) {
            tmp4 = value->f_224;
            tmp2 = value->f_220;
            ptr6[tmp15] = '\0';
            tmp14 = -1;
            if (tmp4 == tmp2) {
                ptr5 = r8u_data_00570fdc;
                r8u_call_003815e0(tmp4 * 4 + (void *)(((u8 *)value)+ 0x228),&ptr5);
                ptr2 = (void *)((void *)(r8u_off((void *)(ptr5), -12)));
                if (ptr2 == (void *)r8u_data_00570fd0) {
                    tmp14 = value->f_224;
                }  else {
                    tmp15 = r8u_call_0035c804((void *)(r8u_off((void *)(ptr5), -4)),0xffffffff);
                    if (tmp15 < 1) {
                        r8u_call_0038142c(ptr2,&tmp10);
                        tmp14 = value->f_224;
                    }  else {
                        tmp14 = value->f_224;
                    }
                }
                *(u8 *)(void *)((u8 *)(value) + ((tmp14) + (0x428))) = 1;
                r8u_call_001899e8(value,(void *)(((u8 *)value)+ 0x224),0x80,1);
                tmp15 = 1;
                if (value->f_224 == value->f_220) {
                    r8u_call_001899e8(value,(void *)(((u8 *)value)+ 0x220),0x80,1);
                }
            }  else {
                tmp15 = 0;
                tmp14 = tmp4;
                r8u_call_001899e8(value,&tmp14,0x80,0xffffffff);
            }
            tmp2 = 0;
            if (tmp6 < 1) {
                return tmp15;
            }
            do {
                tmp3 = ptr6[tmp2];
                tmp4 = tmp2;
                if ((tmp3 != '\n') && (ptr = ptr6 + tmp2 + 1, tmp2 < tmp6)) {
                    tmp3 = ptr->f_0;
                    tmp4 = tmp2 + 1;
                    while( 1 ) {
                        ptr = (void *)(((s8 *)ptr)+ 1);
                        if ((tmp3 == '\n') || (tmp6 <= tmp4)) break;
                        tmp3 = ptr->f_0;
                        tmp4 = tmp4 + 1;
                    }
                }
                if (tmp3 == '\n') {
                    tmp5 = tmp14 * 4;
                    ptr6[tmp4] = '\0';
                    r8u_call_00381eb8(&tmp13,ptr6 + tmp2,ptr3);
                    r8u_call_00385054(tmp5 + (void *)(((u8 *)value)+ 0x228),&tmp13);
                    ptr2 = (void *)((void *)(r8u_off((void *)(tmp13), -12)));
                    if (ptr2 == (void *)r8u_data_00570fd0) {
                        tmp2 = value->f_224;
                    }  else {
                        tmp2 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp13), -4)),0xffffffff);
                        if (tmp2 < 1) {
                            r8u_call_0038142c(ptr2,&tmp9);
                            tmp2 = value->f_224;
                        }  else {
                            tmp2 = value->f_224;
                        }
                    }
                    ptr4 = r8u_data_00570fdc;
                    r8u_call_003815e0(tmp2 * 4 + (void *)(((u8 *)value)+ 0x228),&ptr4);
                    ptr2 = (void *)((void *)(r8u_off((void *)(ptr4), -12)));
                    if (ptr2 == (void *)r8u_data_00570fd0) {
                        tmp14 = value->f_224;
                    }  else {
                        tmp2 = r8u_call_0035c804((void *)(r8u_off((void *)(ptr4), -4)),0xffffffff);
                        if (tmp2 < 1) {
                            r8u_call_0038142c(ptr2,&tmp8);
                            tmp14 = value->f_224;
                        }  else {
                            tmp14 = value->f_224;
                        }
                    }
                    *(u8 *)(void *)((u8 *)(value) + ((tmp14) + (0x428))) = 1;
                    r8u_call_001899e8(value,(void *)(((u8 *)value)+ 0x224),0x80,1);
                    tmp15 = tmp15 + 1;
                    if (value->f_224 == value->f_220) {
                        r8u_call_001899e8(value,(void *)(((u8 *)value)+ 0x220),0x80,1);
                    }
                }  else {
                    tmp5 = tmp14 * 4;
                    r8u_call_00381eb8(&tmp12,ptr6 + tmp2,&tmp11);
                    r8u_call_00385054(tmp5 + (void *)(((u8 *)value)+ 0x228),&tmp12);
                    ptr2 = (void *)((void *)(r8u_off((void *)(tmp12), -12)));
                    if ((ptr2 != (void *)r8u_data_00570fd0) && (tmp2 = r8u_call_0035c804((void *)(r8u_off((void *)(tmp12), -4)),0xffffffff), tmp2 < 1)) {
                        r8u_call_0038142c(ptr2,&tmp7);
                    }
                }
                tmp2 = tmp4 + 1;
            }  while (tmp2 < tmp6);
            return tmp15;
        }
    }
    return 0;
}