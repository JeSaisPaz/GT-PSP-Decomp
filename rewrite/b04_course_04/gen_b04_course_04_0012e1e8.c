/* GT PSP EBOOT 0x0012e1e8 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012e1e8(u32 value1)
{
  Frame_0012e1e8 frame;
  u32 result;
  u32 call_result;
  s32 state;
  u32 word;
  u32 out_value;
  result = FUN_001323fc();
  out_value = FUN_00132578(result, ((u64) (u32) (*((u32 *) (((u8 *) gt_ptr_from_u32(value1)) + 0x14))) << 32) | (u32) (*((u32 *) (((u8 *) gt_ptr_from_u32(value1)) + 0x10))));
  call_result = FUN_001323fc();
  state = FUN_00132544(call_result, out_value, 0x22, frame.slot_30);
  word = 0xffffffff;
  if (state != 0)
  {
    word = (u32) frame.slot_1c;
  }
  return word;
}
