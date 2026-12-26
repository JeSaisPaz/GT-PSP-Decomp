/* GT PSP EBOOT 0x001a6c8c - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_003304e0(void * p0);
extern void r8u_call_0033057c(void * p0);
extern u8 r8u_data_004f0a54[];

u32 r8u_fn_001a6c8c(R8uV001a6c8c_1 * value)
{
    void * tmp = 0;
    void * tmp2 = 0;
    u32 tmp3 = 0;

    r8u_call_003304e0(r8u_data_004f0a54);
    tmp = GT_LOAD_P(void, value->f_28);
    if (tmp == GT_LOAD_P(void, value->f_24)) {
        tmp3 = 0;
    }  else if ((*(u32 *)(void *)((u8 *)(GT_LOAD_P(void, *(GT_PTR32(void) *)(void *)((u8 *)tmp - 4))) + ((0x138))) & 0x100) == 0) {
        do {
            tmp2 = tmp;
            if ((void *)(r8u_off((void *)(tmp2), -4) )== GT_LOAD_P(void, value->f_24)) {
                tmp3 = 0;
                goto label_001a6d14;
            }
            tmp = (void *)(r8u_off((void *)(tmp2), -4));
        }  while ((*(u32 *)(void *)((u8 *)(GT_LOAD_P(void, *(GT_PTR32(void) *)(void *)((u8 *)tmp2 - 8))) + ((0x138))) & 0x100) == 0);
        tmp3 = *(u32 *)(void *)((u8 *)(tmp2) - 8);
    }  else {
        tmp3 = *(u32 *)(void *)((u8 *)(tmp) - 4);
    }
    label_001a6d14: r8u_call_0033057c(r8u_data_004f0a54);
    return tmp3;
}