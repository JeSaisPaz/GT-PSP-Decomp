/* GT PSP EBOOT 0x0012c4d0 - leaf helper */
#include "b04_course_04.h"
#include "../include/gt_div.h"
u32 gen_b04_course_04_0012c4d0(u32 value, u64 *object2, u32 *object3, s32 value4, s32 value5)
{
  Frame_0012c4d0 frame;
  s32 state;
  u32 word;
  u32 result;
  u32 call_result;
  s32 offset;
  u64 out_value;
  state = FUN_0012e05c(value, object2);
  word = 0;
  if (0 < state)
  {
    if (0 < value4)
    {
      offset = 0;
      frame.slot_40[0] = value5;
      do
      {
        out_value = FUN_0012e100(value, GenSrem(offset, state));
        *object2 = out_value;
        result = FUN_0012c458((s32) out_value, (s32) (((u64) out_value) >> 0x20));
        call_result = 0;
        if (0 < ((s32) result))
        {
          if (value5 == 0)
          {
            call_result = FUN_0031acc8();
            call_result = gt_urem(call_result, result);
          }
          else
          {
            call_result = FUN_4218_0031ad60(frame.slot_40);
            call_result = gt_urem(call_result, result);
          }
        }
        offset = offset + 1;
        *object3 = call_result;
        object2 = (u64 *) (((u8 *) object2) + 8);
        object3 = (u32 *) (((u8 *) object3) + 4);
      }
      while (value4 != offset);
    }
    word = 1;
  }
  return word;
}
