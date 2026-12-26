/* GT PSP EBOOT 0x0030ad20 - leaf helper */
#include "gen_bulk2_2c_j.h"

u8 *gen_2c_j_0030ad20(u32 value, GenObj_2c_j_arg1_9eba0d *object2, u8 *object3, u32 value4)
{
  GenFrame_0030ad20 frame;
  s32 *handle;
  s32 word;
  s32 word2;
  s32 word3;
  GenObj_2c_j_0030ad20_ptr2 *entry;
  s32 *handle2;
  GenObj_2c_j_0030ad20_ptr4 *entry2;
  if (GT_LOAD_P(void, object2->f_0) != 0)
  {
    *object3 = 0;
    while (1)
    {
      frame.f_a8 = 0;
      GT_STORE_P(frame.f_b0 , object3);
      frame.f_ac = value4;
      gen_callee_0031f928(&frame.f_b0, GT_LOAD_P(void, object2->f_0));
      gen_callee_0031fa70(&frame.f_b0, value);
      gen_callee_0030ac60(frame.f_60, GT_LOAD_P(void, frame.f_b0));
      handle2 = frame.f_60;
      handle = frame.f_a0;
      do
      {
        entry2 = (void *) handle;
        entry = (void *) handle2;
        word = entry->f_4;
        word2 = entry->f_8;
        word3 = entry->f_c;
        entry2->f_0 = entry->f_0;
        handle2 = ((void *) entry) + 0x10;
        entry2->f_4 = word;
        entry2->f_8 = word2;
        entry2->f_c = word3;
        handle = &entry2->f_10;
      }
      while (handle2 != (frame.f_60 + 0xc));
      word = *handle2;
      word2 = entry->f_14;
      entry2->f_18 = entry->f_18;
      entry2->f_10 = word;
      entry2->f_14 = word2;
      object2 = ((void *) object2) + 4;
      if (frame.f_a0[0] == 0)
      {
        return object3;
      }
      if (GT_LOAD_P(void, object2->f_0) == 0)
        break;
      *object3 = 0;
    }

  }
  return 0;
}
