/* GT PSP EBOOT 0x000dade0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r2_rem_000dade0_op(GenObj_rem_arg0_815167 *value, s32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  GenFrame_000dade0 frame;
  s32 state;
  u32 word;
  GenObj_rem_000dade0_ptr *entry;
  state = gen_callee_af3c56_000da24c(value, 0, 0);
  word = 0;
  if (state != 0)
  {
    entry = ((void *) GT_LOAD_P(GenObj_rem_000dade0_ptr, value->f_c0)) + (value2 * 0x2f8);
    state = entry->f_4;
    if (state == 1)
    {
      state = gen_callee_b4589e_000da3f0(value, value2);
      if (state == 0)
      {
        gen_callee_c7c5f8_000d5bbc(value, 0, 0);
        return 0;
      }
      state = entry->f_4;
    }
    if (state != 3)
    {
      if (GT_LOAD_FN(GenVfn_000dade0_2, value->f_11c) != 0)
      {
        frame.f_30 = entry->f_0;
        frame.f_28 = value->f_128;
        frame.f_2c = entry->f_1c;
        frame.f_24 = 0;
        GT_LOAD_FN(GenVfn_000dade0_2, value->f_11c)(value2, &frame.f_30);
      }
      if ((value3 != '\0') && (value->f_640 != 0))
      {
        GT_LOAD_FN(GenVfn_000dade0_1, GT_LOAD_P(GenVt_000dade0_obj1, ((GenObj_rem_000dade0_obj1 *) GT_LOAD_P(void, value->f_148))->f_0)->f_2c)(GT_LOAD_P(void, value->f_148), value2);
        gen_callee_72ff62_000e1fe4(GT_LOAD_P(void, value->f_640_ptr), GT_LOAD_P(s8, entry->f_2e4));
      }
      gen_callee_a959b8_000e4184(entry);
    }
    gen_callee_c7c5f8_000d5bbc(value, 0, 0);
    word = 1;
  }
  return word;
}
