/* GT PSP EBOOT 0x00048db8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarthin_00048db8(GenObj_front_04_arg0_04c0a8 *object)
{
  GenFrame_00048db8 frame;
  s32 state;
  GenFp_00048db8_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00048db8_ptr, GT_LOAD_P(GenVt_00048db8_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_2c, gen_str_00499094, frame.f_2f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_00048b58);
  gen_callee_4adadf_00386004(object, gen_arru8_004f2f24, gen_code_000491c8);
  gen_callee_4df4b3_00383108(object, gen_str_004990cc, gt_u32_from_ptr((const void *)gen_func_000491e0));
  gen_callee_4df4b3_00383108(object, gen_str_004990d8, gt_u32_from_ptr((const void *)gen_func_00048f78));
  gen_callee_4df4b3_00383108(object, gen_str_004990e4, gt_u32_from_ptr((const void *)gen_func_00048f78));
  gen_callee_9e3c2e_003838e8(object, gen_arru8_004990f0, gt_u32_from_ptr((const void *)gen_func_00048f78), gt_u32_from_ptr((const void *)gen_func_00048f78));
  gen_callee_9e3c2e_003838e8(object, gen_str_004990f8, gt_u32_from_ptr((const void *)gen_func_000489d0), gt_u32_from_ptr((const void *)gen_func_000489d0));
  gen_callee_9e3c2e_003838e8(object, gen_str_00499100, gt_u32_from_ptr((const void *)gen_func_000491e0), gt_u32_from_ptr((const void *)gen_func_000491e0));
  return gen_callee_9e3c2e_003838e8(object, gen_str_00499108, gt_u32_from_ptr((const void *)gen_func_000488e8), gt_u32_from_ptr((const void *)gen_func_000488e8));
}
