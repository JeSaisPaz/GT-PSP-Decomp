/* GT PSP EBOOT 0x002d9114 - leaf helper */
#include "p2r9g_b11_00.h"
s64 p2r9g_p2r9g_b11_00_002d9114(u32 value, u32 value2, u32 value3, s32 value4, float fvalue5)
{
  LocalView_p2r9g_b11_00_002d9114_tmp *object_ptr;
  u64 result;
  u64 call_result;
  s64 out_value;
  object_ptr = (void *) fn_str_findwave_303a_002d7e98(value, value2, 0);
  out_value = -1;
  if (object_ptr != 0)
  {
    result = FUN_0036dce0(object_ptr->u32_c);
    call_result = FUN_0036cf28(0, fvalue5);
    result = FUN_0036d394((s32) result, (s32) (((u64) result) >> 0x20), (s32) call_result, (s32) (((u64) call_result) >> 0x20));
    out_value = FUN_0036b300((s32) result, (s32) (((u64) result) >> 0x20));
    if (value3 != 0)
    {
      out_value = (s64) (s32) gt_u32_from_ptr(FUN_002d8f48(object_ptr, 0, (u32) out_value, (s32) (out_value >> 32), (u32) value4));
    }
  }
  return out_value;
}
