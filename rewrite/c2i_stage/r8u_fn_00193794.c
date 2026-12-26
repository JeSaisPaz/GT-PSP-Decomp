/* GT PSP EBOOT 0x00193794 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001fec2c(u32 p0);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern void r8u_call_00381eb8(void * p0, u32 p1, void * p2);
extern void r8u_call_00384f44(void * p0, void * p1);
extern u64 r8u_call_003e5d90(u32 p0, void * p1);
extern void * r8u_call_003ecbb0(u32 p0);
extern u8 r8u_data_00570fd0[];

void r8u_fn_00193794(u32 value)
{
    R8uV00193794_0 * ptr = 0;
    s32 tmp = 0;
    u32 tmp2 = 0;
    u32 * ptr2 = 0;
    u64 tmp3 = 0;
    u8 tmp4 = 0;
    u8 tmp5 = 0;
    u8 ptr3[2];
    void * tmp6 = 0;
    u32 tmp7 = 0;
    u8 tmp8 = 0;
    struct { GT_PTR32(void) text; GT_PTR32(void) node; } entry = { 0, 0 };
    u32 tmp10 = 0;
    u32 tmp11 = 0;

    (void)tmp8;
    (void)tmp10;

    r8u_call_001fec2c(value);
    ptr = (void *)r8u_call_003ecbb0(0);
    tmp3 = r8u_make_u64(tmp11,tmp7);
    if (ptr != 0) {
        tmp2 = ptr->f_0;
        while( 1 ) {
            tmp11 = (u32)((u64)tmp3 >> 0x20);
            tmp7 = (u32)tmp3;
            r8u_call_00381eb8(&tmp6,tmp2,ptr3);
            r8u_call_00384f44(&entry,&tmp6);
            GT_STORE_P(entry.node, ptr);
            tmp3 = r8u_call_003e5d90(value,&entry);
            tmp7 = (u32)tmp3;
            ptr2 = (void *)((void *)(r8u_off(GT_LOAD_P(void, entry.text), -12)));
            tmp11 = r8u_set_byte(tmp11, 0, ((u8)((u64)tmp3 >> 0x20)));
            tmp8 = (u8)tmp11;
            tmp10 = tmp7;
            if (ptr2 != (void *)r8u_data_00570fd0) {
                tmp11 = (s32)((u64)tmp3 >> 0x20);
                tmp = r8u_call_0035c804((void *)(r8u_off(GT_LOAD_P(void, entry.text), -4)),0xffffffff);
                tmp3 = r8u_make_u64(tmp11,tmp7);
                if (tmp < 1) {
                    r8u_call_0038142c(ptr2,&tmp5);
                    tmp3 = r8u_make_u64(tmp11,tmp7);
                }
            }
            tmp11 = (u32)((u64)tmp3 >> 0x20);
            tmp7 = (u32)tmp3;
            ptr2 = (void *)((void *)(r8u_off((void *)(tmp6), -12)));
            if ((ptr2 != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(tmp6), -4)),0xffffffff), tmp3 = r8u_make_u64(tmp11,tmp7), tmp < 1)) {
                r8u_call_0038142c(ptr2,&tmp4);
                tmp3 = r8u_make_u64(tmp11,tmp7);
            }
            ptr = (void *)GT_LOAD_P(void, ptr->f_c);
            if (ptr == 0) break;
            tmp2 = ptr->f_0;
        }
    }
    return;
}