/* GT PSP EBOOT 0x00231c30 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_keepmusic_00231c30(GenObj_save_23_arg0_e512d1 *object)
{
  GenFrame_00231c30 frame;
  s32 state;
  GenFp_00231c30_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_00231c30_ptr, GT_LOAD_P(GenVt_00231c30_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a8f04, frame.f_1f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_00232cec);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_arru8_004a8f68, gen_func_0023276c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8f70, gen_func_002315fc);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_arru8_004a8f78, gen_func_00232608);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8f80, gen_func_0023250c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8f8c, gen_func_00232438);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8f98, gen_func_00232364);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8fa4, gen_func_00231648);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8fb0, gen_func_00231b8c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8fc0, gen_func_00232240);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8fcc, gen_func_00232104);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8fd8, gen_func_002328a4);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8fe8, gen_func_00231694);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8ff4, gen_func_002316e0);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9000, gen_func_002318f0);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9010, gen_func_00231eec);
  gen_callee_753dff_fix3524c1_0038951c(object, gen_arru8_004a9024, gen_func_00231978, 0);
  gen_callee_753dff_fix3524c1_0038951c(object, gen_str_004a902c, gen_func_002319dc, 0);
  gen_callee_9e3c2e_fix560895_003838e8(object, gen_str_004a9034, gen_func_00231a40, gen_func_00231774);
  return gen_callee_9e3c2e_fix560895_003838e8(object, gen_str_004a903c, gen_func_00231aa4, gen_func_00231aa4);
}
