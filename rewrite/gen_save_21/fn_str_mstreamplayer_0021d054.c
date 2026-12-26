/* GT PSP EBOOT 0x0021d054 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mstreamplayer_0021d054(GenObj_save_21_arg0_666f1c *object)
{
  GenFrame_0021d054 frame;
  s32 state;
  GenFp_0021d054_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0021d054_ptr, GT_LOAD_P(GenVt_0021d054_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a67f4, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_0021ce80);
  gen_callee_4df4b3_00383108(object, gen_arru8_004a6848, gt_u32_from_ptr((const void *)gen_func_0021d3c0));
  gen_callee_4df4b3_00383108(object, gen_str_004a6850, gt_u32_from_ptr((const void *)gen_func_0021cd48));
  gen_callee_4df4b3_00383108(object, gen_str_004a6858, gt_u32_from_ptr((const void *)gen_func_0021d1bc));
  gen_callee_4df4b3_00383108(object, gen_arru8_004a6860, gt_u32_from_ptr((const void *)gen_func_0021cd94));
  return gen_callee_9e3c2e_003838e8(object, gen_str_004a6868, gt_u32_from_ptr((const void *)gen_func_0021cec0), gt_u32_from_ptr((const void *)gen_func_0021cec0));
}
