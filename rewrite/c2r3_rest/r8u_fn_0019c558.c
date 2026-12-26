/* GT PSP EBOOT 0x0019c558 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00199050(u32 p0, u32 p1);
extern u32 r8u_call_0035c804(void * p0, u32 p1);
extern void r8u_call_0038142c(void * p0, void * p1);
extern u8 r8u_data_004c9990[];
extern u8 r8u_data_004c99c0[];
extern u8 r8u_data_00570fd0[];
extern u8 r8u_data_00570fdc[];

u32 r8u_fn_0019c558(u32 value, R8uV0019c558_x * other, float fvalue3)
{
  (void) fvalue3;
    s32 tmp = 0;
    u32 * ptr = 0;
    u8 bytes[4];
    void * ptr4 = 0;
    u32 record[4];

    /* one four-word record at sp+4: table, string rep, -1, out-byte pointer (sp+1); the
       slot may replace the rep, so it is read back from the record */
    record[0] = gt_u32_from_ptr(r8u_data_004c99c0);
    record[1] = gt_u32_from_ptr(r8u_data_00570fdc);
    record[2] = 0xffffffff;
    record[3] = gt_u32_from_ptr(&bytes[1]);
    r8u_vcfn_0019c558_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019c558_1, other->f_0)->f_8), other, record);
    ptr4 = gt_ptr_from_u32(record[1]);
    ptr = (void *)((void *)(r8u_off((void *)(ptr4), -12)));
    record[0] = gt_u32_from_ptr(r8u_data_004c9990);
    if ((ptr != (void *)r8u_data_00570fd0) && (tmp = r8u_call_0035c804((void *)(r8u_off((void *)(ptr4), -4)),0xffffffff), tmp < 1)) {
        r8u_call_0038142c(ptr,bytes);
    }
    return r8u_call_00199050(value,bytes[1]);
}
