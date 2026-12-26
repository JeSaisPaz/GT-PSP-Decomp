/* GT PSP EBOOT 0x001668f8 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001668f8(Arg0Object_5b6817 *value)
{
  Frame_001668f8 frame;
  u32 state;
  LocalView_b05_ui_r2_00_001668f8_tmp2 *object_ptr;
  u32 word;
  float value_f;
  s32 status;
  status = FUN_00162174(value);
  if (status != 0)
  {
    FUN_b940_0016635c(value, 0, 0, &frame.slot_20, frame.slot_1c);
    object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001668f8_tmp2, value->ptr_80);
    if (object_ptr->f32_18 == frame.slot_20)
    {
      value_f = object_ptr->f32_1c;
    }
    else
    {
      object_ptr->f32_18 = frame.slot_20;
      object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001668f8_tmp2, value->ptr_80);
      value->u32_e4 = value->u32_e4 | 8;
      value_f = object_ptr->f32_1c;
    }
    if (value_f == frame.slot_1c[0])
    {
      word = object_ptr->u32_30;
    }
    else
    {
      object_ptr->f32_1c = frame.slot_1c[0];
      object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001668f8_tmp2, value->ptr_80);
      value->u32_e4 = value->u32_e4 | 8;
      word = object_ptr->u32_30;
    }
    state = (value->u32_e0 & 0x7fff) >> 0xe;
    if (state != ((word & 0x1fff) >> 0xc))
    {
      object_ptr->u32_30 = (word & 0xffffefff) | (state << 0xc);
      value->u32_e4 = value->u32_e4 | 4;
    }
  }
  return;
}
