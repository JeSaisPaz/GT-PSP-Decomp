/* GT PSP EBOOT 0x000b7ed4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
extern u8 gen_data_00485dd0[];

s32 r2_rem_000b7ed4_op(float value_float, float fvalue2, float fvalue3, GenObj_rem_arg3_b16975 *object4, u32 value5)
{
  u32 value = gt_fpu_bits(value_float);
  GenFrame_000b7ed4 frame;
  GenObj_rem_000b7ed4_ptr *entry;
  s32 state;
  s32 state2;
  s32 *handle;
  s32 word;
  float fvalue;
  float fvalue4;
  frame.f_90 = 1;
  handle = gen_arrs32_00485dc4;
  word = 6;
  fvalue4 = 3.4028235e+38f;
  frame.f_8c = 0;
  frame.f_7c = 0;
  (void) state;
  frame.f_84 = value5;
  frame.f_80 = value;
  while (1)
  {
    state2 = *handle;
    handle = ((void *) handle) + 4;
    state = GT_LOAD_FN(GenVfn_000b7ed4_1, GT_LOAD_P(GenVt_000b7ed4_object4, object4->f_0)->f_24)(object4, state2);
    if (state2 == state)
    {
      frame.f_88 = state2;
      entry = (void *) GT_LOAD_FN(GenVfn_000b7ed4_2, GT_LOAD_P(GenVt_000b7ed4_object4, object4->f_0)->f_1c)(object4);
      state = GT_LOAD_FN(GenVfn_000b7ed4_3, GT_LOAD_P(GenVt_000b7ed4_ptr, entry->f_0)->f_8)(entry, object4, &frame.f_90);
      if ((state != 0) && ((fvalue = GenAddF(GenMulF(GenSubF(frame.f_68, fvalue2), GenSubF(frame.f_68, fvalue2)), GenMulF(GenSubF(frame.f_64, fvalue3), GenSubF(frame.f_64, fvalue3))), fvalue < fvalue4)))
      {
        word = state2;
        fvalue4 = fvalue;
      }
    }
    if (handle == ((s32 *) (void *) gen_data_00485dd0))
      break;
    (void) state;
  }

  return word;
}
