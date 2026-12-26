/* GT PSP EBOOT 0x000892e8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000892e8(GenObj_front_08_arg0_3dffda *object, u32 value2, u16 *object3, s32 value4, u32 value5_word, u32 value6_word)
{
  u8 value5 = (u8) value5_word;
  u8 value6 = (u8) value6_word;
  GenFrame_000892e8 frame;
  u16 result;
  GenObj_front_08_000892e8_tmp *entry;
  s32 offset;
  if (0 < value4)
  {
    offset = 0;
    do
    {
      result = *object3;
      frame.f_40[0] = result;
      entry = gen_callee_a36651_000d72c8(object->f_4, result);
      if (entry == 0)
      {
        GT_LOAD_FN(GenVfn_000892e8_1, GT_LOAD_P(GenVt_000892e8_object, object->f_0)->f_6c)(object, value2, frame.f_40, 1, value5, value6);
      }
      else
      {
        entry = gen_callee_0cd8fb_000d6788(object->f_4, result);
        gen_callee_473d0c_00089088(object, value2, result, entry->f_70, 1);
      }
      offset = offset + 1;
      object3 = ((void *) object3) + 2;
    }
    while (value4 != offset);
  }
  return;
}
