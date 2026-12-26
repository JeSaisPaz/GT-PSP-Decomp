/* GT PSP EBOOT 0x002dfa64 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002dfa64(Arg0Object_9bc0d3 *value, Arg1Object_5f5451 *value2)
{
  Frame_002dfa64 frame;
  LocalView_p2_b11_00_002dfa64_ptr *object_ptr;
  LocalView_p2_b11_00_002dfa64_tmp *item_ptr;
  u32 word;
  item_ptr = 0;
  if ((-1) < GT_LOAD_P(LocalView_p2_b11_00_002dfa64_tmp, value->ptr_18)->s32_8)
  {
    item_ptr = GT_LOAD_P(LocalView_p2_b11_00_002dfa64_tmp, value->ptr_18);
  }
  word = value2->u32_4;
  while (item_ptr != 0)
  {
    frame.slot_60 = 8;
    frame.slot_5c = word;
    FUN_002e45e8((s32) item_ptr->s16_1a, &frame.slot_60);
    object_ptr = ((void *) item_ptr) + 4;
    item_ptr->u8_55 = 1;
    item_ptr = GT_LOAD_P(LocalView_p2_b11_00_002dfa64_tmp, object_ptr->ptr_0);
    if (GT_LOAD_P(LocalView_p2_b11_00_002dfa64_tmp, object_ptr->ptr_0)->s32_8 < 0)
    {
      item_ptr = 0;
    }
  }

  return;
}
