/* GT PSP EBOOT 0x0022fd28 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_getbysecond_0022fd28(GenObj_save_22_arg0_90e01d *object)
{
  GenFrame_0022fd28 frame;
  s32 state;
  GenFp_0022fd28_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_0022fd28_ptr, GT_LOAD_P(GenVt_0022fd28_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a8cec, frame.f_1f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_0041703c);
  gen_callee_4adadf_00386004(object, gen_arru8_004f2f24, gen_code_0022f140);
  gen_callee_b2a01f_003838e8(object, gen_str_004a8d5c, gen_code_00417288, gen_code_00417008);
  gen_callee_b2a01f_003838e8(object, gen_arru8_004a8d6c, gen_code_00417254, gen_code_00416fd4);
  gen_callee_b2a01f_003838e8(object, gen_str_004a8d74, gen_code_00417220, gen_code_00416fa0);
  gen_callee_b2a01f_003838e8(object, gen_arru8_004a8d7c, gen_code_004171ec, gen_code_00416f6c);
  gen_callee_b2a01f_003838e8(object, gen_arru8_004a8d80, gen_code_004171b8, gen_code_00416f38);
  gen_callee_b2a01f_003838e8(object, gen_str_004a8d88, gen_code_00417184, gen_code_00416f04);
  gen_callee_b2a01f_003838e8(object, gen_str_004a8d90, gen_code_00417150, gen_code_00416ed0);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8d98, gen_func_0022ffac);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8da0, gen_func_0022f97c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8da8, gen_func_0022faa8);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8db0, gen_func_0022fbd4);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8dbc, gen_func_0022f644);
  gen_callee_0114d9_fix02483b_00382fb0(object, gen_str_004a8dc8, gen_func_0022fc70);
  return gen_callee_883ef7_0038951c(object, gen_arru8_004a8dd8, gen_code_0041711c, 0);
}
