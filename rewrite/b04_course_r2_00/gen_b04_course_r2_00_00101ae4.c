/* GT PSP EBOOT 0x00101ae4 - leaf helper */
#include "b04_course_r2_00.h"
#include "../include/gt_div.h"
void gen_b04_course_r2_00_00101ae4(Arg0Object_3b13cf *value)
{
  Frame_00101ae4 frame;
  s32 *aux_ptr;
  u32 offset;
  s32 word;
  s32 state;
  void *temp_ptr;
  u32 delta;
  s32 distance;
  s32 status;
  LocalView_b04_course_r2_00_00101ae4_tmp8 *object_ptr;
  s32 result;
  if (GT_LOAD_P(LocalView_b04_course_r2_00_NestedView_00101ae4_1, value->ptr_48)->s32_84 == 0)
  {
    object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_00101ae4_tmp8, value->ptr_a8);
    state = 0;
    result = 0;
    if (object_ptr != 0)
    {
      result = object_ptr->s32_10;
      state = object_ptr->s32_c;
    }
    frame.slot_30[1] = 4;
    aux_ptr = (s32 *) (((u8 *) frame.slot_30) + 4);
    if (gt_sdiv(state, result) < 4)
    {
      aux_ptr = frame.slot_30;
    }
    frame.slot_30[0] = gt_sdiv(state, result);
    state = *aux_ptr;
    if (0 < state)
    {
      delta = 0;
      offset = 0;
      distance = 0;
      do
      {
        word = offset + delta;
        status = distance + 1;
        delta = delta + (result * result);
        temp_ptr = 0;
        if (object_ptr != 0)
        {
          temp_ptr = ((u8 *) (((void *) object_ptr) + (word >> 1))) + 0x80;
        }
        FUN_002f3c8c(distance, temp_ptr, result, result, 8);
        offset = delta >> 0x1f;
        distance = status;
      }
      while (state != status);
    }
  }
  else
  {
    FUN_002f3cb8(*((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x48)))) + 0x84)));
  }
  return;
}
