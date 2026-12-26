/* GT PSP EBOOT 0x000b9c24 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
extern u8 gen_data_00485df4[];

s32 r2_rem_000b9c24_op(float value_float, float fvalue2, float fvalue3, float fvalue4, GenObj_rem_arg4_b8db47 *object5, u32 value6)
{
  u32 value = gt_fpu_bits(value_float);
  GenFrame_000b9c24 frame;
  GenObj_rem_000b9c24_ptr *entry;
  s32 state;
  s32 state2;
  GenObj_rem_000b9c24_ptr2 *entry2;
  s32 state3;
  float fvalue;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  fvalue9 = 0.0f;
  fvalue8 = 0.0f;
  entry2 = (void *) gen_arrs32_00485de0;
  state3 = -1;
  fvalue6 = 3.4028235e+38f;
  frame.f_9c = 1;
  frame.f_a0 = 1;
  frame.f_8c = 0;
  (void) state;
  frame.f_94 = value6;
  frame.f_90 = value;
  while (1)
  {
    state2 = entry2->f_0_s32;
    entry2 = ((void *) entry2) + 4;
    state = GT_LOAD_FN(GenVfn_000b9c24_1, GT_LOAD_P(GenVt_000b9c24_object5, object5->f_0)->f_24)(object5, state2);
    if (state2 == state)
    {
      frame.f_98 = state2;
      entry = (void *) GT_LOAD_FN(GenVfn_000b9c24_2, GT_LOAD_P(GenVt_000b9c24_object5, object5->f_0)->f_1c)(object5);
      state = GT_LOAD_FN(GenVfn_000b9c24_3, GT_LOAD_P(GenVt_000b9c24_ptr, entry->f_0)->f_8)(entry, object5, &frame.f_a0);
      if ((state != 0) && ((fvalue = (float) gen_callee_077832_00345d7c(GenAddF(GenMulF(GenSubF(frame.f_78, fvalue2), GenSubF(frame.f_78, fvalue2)), GenMulF(GenSubF(frame.f_74, fvalue3), GenSubF(frame.f_74, fvalue3)))), fvalue < fvalue6)))
      {
        state3 = state2;
        fvalue6 = fvalue;
        fvalue8 = frame.f_78;
        fvalue9 = frame.f_74;
      }
    }
    if (((void *) entry2) == ((s32 *) (void *) gen_data_00485df4))
      break;
    (void) state;
  }

  if (state3 == 9)
  {
    state3 = GT_LOAD_FN(GenVfn_000b9c24_1, GT_LOAD_P(GenVt_000b9c24_object5, object5->f_0)->f_24)(object5, 2);
  }
  else
    if (state3 == 8)
  {
    state3 = GT_LOAD_FN(GenVfn_000b9c24_1, GT_LOAD_P(GenVt_000b9c24_object5, object5->f_0)->f_24)(object5, 1);
  }
  if (state3 == (-1))
  {
    state3 = 6;
  }
  else
    if (fvalue6 <= fvalue4)
  {
    return state3;
  }
  frame.f_98 = GT_LOAD_FN(GenVfn_000b9c24_1, GT_LOAD_P(GenVt_000b9c24_object5, object5->f_0)->f_24)(object5, 3);
  if (frame.f_98 == 3)
  {
    entry2 = (void *) GT_LOAD_FN(GenVfn_000b9c24_2, GT_LOAD_P(GenVt_000b9c24_object5, object5->f_0)->f_1c)(object5);
    state = GT_LOAD_FN(GenVfn_000b9c24_3, GT_LOAD_P(GenVt_000b9c24_ptr2, entry2->f_0)->f_8)(entry2, object5, &frame.f_a0);
    if (state != 0)
    {
      fvalue7 = GenSubF(frame.f_78, fvalue2);
      fvalue5 = GenSubF(frame.f_74, fvalue3);
      fvalue = (float) gen_callee_077832_00345d7c(GenAddF(GenMulF(fvalue7, fvalue7), GenMulF(fvalue5, fvalue5)));
      if ((fvalue4 < GenSubF(fvalue6, fvalue)) && (((fvalue < fvalue4) || (50.0f <= fvalue6)) || (0.0f < GenAddF(GenMulF(fvalue7, GenSubF(fvalue8, fvalue2)), GenMulF(fvalue5, GenSubF(fvalue9, fvalue3))))))
      {
        state3 = 3;
      }
    }
  }
  return state3;
}
