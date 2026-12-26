/* GT PSP EBOOT 0x0012d56c - leaf helper */
#include "p2r5_b04_00.h"
#include "../include/gt_div.h"
u32 p2r5_p2r5_b04_00_0012d56c(void *value, u32 value2, Arg2Object_cd63f9 *object3, u32 *object4, s32 value5, s32 value6)
{
  Frame_0012d56c frame;
  u32 result;
  u32 call_result;
  Arg2Object_cd63f9 *object_ptr;
  u32 out_value;
  u32 status_value;
  s32 offset;
  result = 0;
  if (0 < ((s32) value2))
  {
    if (0 < value5)
    {
      offset = 0;
      frame.slot_40[0] = value6;
      do
      {
        if (value6 == 0)
        {
          call_result = FUN_0031acc8();
        }
        else
        {
          call_result = FUN_4218_0031ad60(frame.slot_40);
        }
        object_ptr = (gt_urem(call_result, value2) * 8) + value;
        result = object_ptr->u32_0;
        status_value = object_ptr->u32_4;
        object3->u32_0 = result;
        object3->u32_4 = status_value;
        call_result = FUN_0012c458(result, status_value);
        out_value = 0;
        if (0 < ((s32) call_result))
        {
          if (value6 == 0)
          {
            out_value = FUN_0031acc8();
            out_value = gt_urem(out_value, call_result);
          }
          else
          {
            out_value = FUN_4218_0031ad60(frame.slot_40);
            out_value = gt_urem(out_value, call_result);
          }
        }
        offset = offset + 1;
        *object4 = out_value;
        object3 = ((void *) object3) + 8;
        object4 = (u32 *) (((u8 *) object4) + 4);
      }
      while (value5 != offset);
    }
    result = 1;
  }
  return result;
}
