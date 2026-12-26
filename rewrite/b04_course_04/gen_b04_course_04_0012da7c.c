/* GT PSP EBOOT 0x0012da7c - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012da7c(u32 value1)
{
  Frame_0012da7c frame;
  u32 result;
  u32 call_result;
  s32 state;
  result = FUN_001323fc();
  result = FUN_00132578(result, ((u64) (u32) (*((u32 *) (((u8 *) gt_ptr_from_u32(value1)) + 0x14))) << 32) | (u32) (*((u32 *) (((u8 *) gt_ptr_from_u32(value1)) + 0x10))));
  call_result = FUN_001323fc();
  state = FUN_00132544(call_result, result, 0x22, frame.slot_30);
  result = 0xffffffff;
  if (state != 0)
  {
    result = frame.slot_30[0];
  }
  return result;
}
