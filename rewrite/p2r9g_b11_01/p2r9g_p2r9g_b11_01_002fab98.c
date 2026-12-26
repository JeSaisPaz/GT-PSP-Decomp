/* GT PSP EBOOT 0x002fab98 - leaf helper */
#include "p2r9g_b11_01.h"
void p2r9g_p2r9g_b11_01_002fab98(Arg0Object_643282 *value, Arg1Object_5f8e73 *object2)
{
  Frame_002fab98 frame;
  u32 word;
  u32 data_word;
  data_word = object2->u32_8;
  word = object2->u32_4;
  value->u32_50 = object2->u32_0;
  value->u32_54 = word;
  value->u32_58 = data_word;
  if (GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fab98_1, value->ptr_d8)->f32_60 == 0.0f)
  {
    value->f32_44 = GenBitsF32((u32) 0);
    value->f32_4c = GenBitsF32((u32) 0);
    value->f32_48 = GenBitsF32((u32) 0);
  }
  else
  {
    u64 pair;
    frame.slot_50 = FUN_00441f94(((void *) value) + 0x5c);
    pair = FUN_00441e18(&frame.slot_50, &value->u32_50);
    thunk_FUN_fix83cc14_0044236c(frame.slot_44, gt_ptr_from_u32(*(const u32 *) gt_ptr_from_u32((u32) pair)));
    FUN_004428e4(&value->f32_44, frame.slot_44, (u32) (pair >> 32));
  }
}
