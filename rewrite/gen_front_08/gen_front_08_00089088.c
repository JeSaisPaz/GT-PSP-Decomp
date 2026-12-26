/* GT PSP EBOOT 0x00089088 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00089088(GenObj_front_08_arg0_c35ca8 *object, u32 value2, u32 value3, u32 value4, u32 value5_word)
{
  u8 value5 = (u8) value5_word;
  GenFrame_00089088 frame;
  u8 word;
  GenObj_front_08_00089088_ptr *entry;
  s32 state;
  s32 offset;
  entry = gen_callee_27fbcc_0009010c(GT_LOAD_P(GenObj_front_08_00089088_ptr, object->f_c));
  frame.f_30[0] = (u16) value3;
  offset = *(const s32 *) (const void *) entry;
  if (offset == 1)
  {
    word = ((u32) entry->f_c) < value4;
    if ((entry->f_c == 0) && ((word = ((u32) entry->f_8) < value4, entry->f_8 == 0)))
    {
      if (entry->f_4 == 0)
      {
        goto label_1;
      }
      word = ((u32) entry->f_4) < value4;
    }
  }
  else
  {
    if (offset == 2)
    {
      offset = gen_callee_c80bf9_000d61c8(GT_LOAD_P(GenObj_front_08_GenObjNest_00089088_1, object->f_4), value3);
      state = entry->f_c;
      if ((state == 0) && ((state = entry->f_8, state == 0)))
      {
        state = entry->f_4;
      }
      if (state < 1)
      {
        goto label_1;
      }
      word = state < (offset + 1);
    }
    else
    {
      if (offset != 4)
      {
        goto label_1;
      }
      offset = 0;
      if (GT_LOAD_P(GenObj_front_08_GenObjNest_00089088_1, object->f_4)->f_628 != 0)
      {
        offset = gen_callee_cd8ffc_000caf68(gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x4)))) + 0x628))));
      }
      state = entry->f_c;
      if ((state == 0) && ((state = entry->f_8, state == 0)))
      {
        state = entry->f_4;
      }
      word = offset < state;
      if (state < 1)
      {
        goto label_1;
      }
    }
  }
  if (word)
  {
    GT_LOAD_FN(GenVfn_00089088_1, GT_LOAD_P(GenVt_00089088_ptr, *(const u32 *) (const void *) object)->f_70)(object, value2, frame.f_30, 1, 0, 0);
    return;
  }
  label_1:
  GT_LOAD_FN(GenVfn_00089088_1, GT_LOAD_P(GenVt_00089088_ptr, *(const u32 *) (const void *) object)->f_6c)(object, value2, frame.f_30, 1, 0, value5);

  return;
}
