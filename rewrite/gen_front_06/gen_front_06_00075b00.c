/* GT PSP EBOOT 0x00075b00 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00075b00(u32 *object, u32 value2)
{
  GenFrame_00075b00 frame;
  void *handle;
  void *handle2;
  GenObj_front_06_00075b00_ptr *entry;
  s32 state;
  u32 state2;
  u32 state3;
  float fvalue;
  float fvalue2;
  u64 result;
  u32 result2;
  void *handle3;
  u64 result3;
  gen_callee_8f6f21_002b45f0(frame.f_4c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_4c);
  result2 = gen_callee_5eb279_00373bfc(handle);
  handle2 = gen_callee_638d9f_002b456c(frame.f_4c);
  result = gen_callee_58fe79_00373bf4(handle2);
  fvalue = (float) gen_callee_67da7e_0036dec8((s32) result, (s32) (((u64) result) >> 0x20));
  handle3 = gen_callee_638d9f_002b456c(frame.f_4c);
  result3 = gen_callee_58fe79_00373bf4(handle3);
  fvalue2 = (float) gen_callee_67da7e_0036dec8((s32) result3, (s32) (((u64) result3) >> 0x20));
  if (0 < frame.f_44)
  {
    fvalue = GenMulF(fvalue, 1024.0f);
    if (2.1474836e+09f <= fvalue)
    {
      fvalue = GenSubF(fvalue, 2.1474836e+09f);
    }
    fvalue2 = GenMulF(fvalue2, 1024.0f);
    state3 = ((s32) fvalue) << 10;
    if (2.1474836e+09f <= fvalue2)
    {
      fvalue2 = GenSubF(fvalue2, 2.1474836e+09f);
    }
    state2 = ((s32) fvalue2) << 10;
    if ((frame.f_44 < 3) && ((state2 = 0, frame.f_44 == 1)))
    {
      state3 = 0;
    }
    else
    {
      if (0x800000 < state2)
      {
        state2 = 0x800000;
      }
      if (0x800000 < state3)
      {
        state3 = 0x800000;
      }
    }
    entry = gen_callee_e3bb4c_00067080(*object);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_00075b00_1, GT_LOAD_P(GenVt_00075b00_ptr, entry->f_0)->f_8)(entry, result2, state3, state2);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_4c[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_4c[0]) + (-0xc), frame.f_50);
  }
  return;
}
