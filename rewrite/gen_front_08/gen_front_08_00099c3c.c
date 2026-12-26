/* GT PSP EBOOT 0x00099c3c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00099c3c(GenObj_front_08_arg0_ddd8e4 *object, u32 *object2, GenObj_front_08_arg2_f709ae *object3, u32 value4_word, u32 value5_word, u32 value6, u32 value7, float fvalue8, float fvalue9)
{
  (void) fvalue8;
  (void) fvalue9;
  u8 value4 = (u8) value4_word;
  u8 value5 = (u8) value5_word;
  u8 word;
  s32 state;
  s32 *handle;
  handle = ((void *) object) + 0x30;
  if ((value4 != '\0') && ((state = GT_LOAD_FN(GenVfn_00099c3c_1, GT_LOAD_P(GenVt_00099c3c_object, object->f_0)->f_20)(object), state != 0)))
  {
    state = GT_LOAD_FN(GenVfn_00099c3c_2, GT_LOAD_P(GenVt_00099c3c_object3, object3->f_0)->f_30)(object3);
    word = 1;
    if (state == 0)
      goto label_1;
  }
  word = 0;
  label_1:
  if (!word)
  {
    value6 = 3;
  }

  gen_callee_de115a_0010d284(handle, value6);
  gen_callee_899e05_0010d26c(handle, value5);
  gen_callee_863915_0010d278(handle, value7);
  gen_callee_35fcfc_0011170c(handle, *object2, object3);
  return;
}
