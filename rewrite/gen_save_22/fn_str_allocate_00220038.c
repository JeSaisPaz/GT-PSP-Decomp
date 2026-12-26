/* GT PSP EBOOT 0x00220038 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_allocate_00220038(GenObj_save_22_arg0_bbc461 *object)
{
  GenFrame_00220038 frame;
  s32 state;
  GenFp_00220038_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_00220038_ptr, GT_LOAD_P(GenVt_00220038_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a6ce0, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  state2 = gen_callee_4ef2fb_00272a94();
  if (state2 != 0)
  {
    gen_callee_7ab760_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    gen_callee_7f1271_00257930(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x38))));
  }
  object->f_38 = state2;
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_00221258);
  gen_callee_0114d9_fix02483b_00382fb0(object, gen_str_004a6d4c, gen_func_002203fc);
  gen_callee_0114d9_fix02483b_00382fb0(object, gen_str_004a6d58, gen_func_002202f8);
  gen_callee_4df4b3_00383108(object, gen_str_004a6d68, gt_u32_from_ptr((const void *)gen_func_0021fe10));
  gen_callee_4df4b3_00383108(object, gen_arru8_004a6d74, gt_u32_from_ptr((const void *)gen_func_0022105c));
  gen_callee_4df4b3_00383108(object, gen_arru8_004a6d7c, gt_u32_from_ptr((const void *)gen_func_0021fdc4));
  gen_callee_4df4b3_00383108(object, gen_arru8_004a6d84, gt_u32_from_ptr((const void *)gen_func_0021fd78));
  gen_callee_4df4b3_00383108(object, gen_str_004a6d8c, gt_u32_from_ptr((const void *)gen_func_00220b0c));
  gen_callee_4df4b3_00383108(object, gen_str_004a6da0, gt_u32_from_ptr((const void *)gen_func_00220a54));
  gen_callee_b2a01f_003838e8(object, gen_str_004a6db4, gen_code_00415b74, gen_code_004157f8);
  gen_callee_b2a01f_003838e8(object, gen_str_004a6dc8, gen_code_00415b40, gen_code_004157c4);
  gen_callee_b2a01f_003838e8(object, gen_str_004a6ddc, gen_code_00415a24, gen_code_004156c0);
  gen_callee_b2a01f_003838e8(object, gen_str_004a6de8, gen_code_004159f0, gen_code_0041568c);
  gen_callee_b2a01f_003838e8(object, gen_str_004a6df8, gen_code_004159bc, gen_code_00415658);
  gen_callee_b2a01f_003838e8(object, gen_str_004a6e08, gen_code_00415988, gen_code_00415624);
  gen_callee_b2a01f_003838e8(object, gen_str_004a6e14, gen_code_00415954, gen_code_004155f0);
  gen_callee_b2a01f_003838e8(object, gen_str_004a6e20, gen_code_00415920, gen_code_004155bc);
  return gen_callee_b2a01f_003838e8(object, gen_str_004a6e30, gen_code_004158ec, gen_code_00415588);
}
