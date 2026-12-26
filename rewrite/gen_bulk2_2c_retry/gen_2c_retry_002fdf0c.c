/* GT PSP EBOOT 0x002fdf0c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_2c_retry_002fdf0c(u32 value, u32 value2, u32 value3, s32 value4, u32 value5, u32 value6, u32 value7, s32 value8, u32 value9, u32 value10, u32 value11, u32 value12)
{
  GenFrame_002fdf0c frame;
  void *handle;
  if (value4 < value8)
  {
    /* The original passes the unadjusted value3 here; only the else path flips it. */
    return gen_callee_4b14b4_002fdd1c((void *) ((__UINTPTR_TYPE__) value), (void *) ((__UINTPTR_TYPE__) value2), value3, value4, value5, value6, (void *) ((__UINTPTR_TYPE__) value7), (u32) value8, value9, value10, (void *) ((__UINTPTR_TYPE__) value11), (void *) ((__UINTPTR_TYPE__) value12));
  }
  else
  {
    if (value3 != 2)
    {
      value3 = value3 ^ 1;
    }
    handle = gen_callee_cb6625_00442d64(value12);
    gen_callee_60a258_003aa364(frame.f_3c, handle);
    return gen_callee_e0a54f_002fdd1c(value, value2, value3, value8, value9, value10, gt_ptr_from_u32(value11), value4, value5, value6, gt_ptr_from_u32(value7), frame.f_3c, handle);
  }
}
