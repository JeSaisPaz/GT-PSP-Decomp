/* GT PSP EBOOT 0x0022db54 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_postbytedata_0022db54(GenObj_save_22_arg0_136649 *object)
{
  GenFrame_0022db54 frame;
  s32 state;
  GenFp_0022db54_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0022db54_ptr, GT_LOAD_P(GenVt_0022db54_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_2c, gen_str_004a8a44, frame.f_2f);
  (*word)(object, frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), &frame.f_30);
  }
  handle = gen_callee_1b2fd9_00272a94();
  if (handle != 0)
  {
    gen_callee_ff2808_00257a08(handle);
  }
  if (GT_LOAD_P(s32, object->f_38) != 0)
  {
    gen_callee_05bdeb_00257930(GT_LOAD_P(s32, object->f_38));
  }
  GT_STORE_P(object->f_38_ptr1 , handle);
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_0022da88);
  gen_callee_0114d9_fix02483b_00382fb0(object, gen_arru8_004a8a4c, gen_func_0022dac8);
  gen_callee_0114d9_fix02483b_00382fb0(object, gen_arru8_004a8a54, gen_func_0022dac8);
  gen_callee_0114d9_fix02483b_00382fb0(object, gen_str_004a8a58, gen_func_0022db0c);
  gen_callee_0114d9_fix02483b_00382fb0(object, gen_str_004a8a68, gen_func_0022db0c);
  return gen_callee_0114d9_fix02483b_00382fb0(object, gen_str_004a8a78, gen_func_0022dac8);
}
