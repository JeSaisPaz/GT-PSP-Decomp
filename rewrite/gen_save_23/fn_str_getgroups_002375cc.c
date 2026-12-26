/* GT PSP EBOOT 0x002375cc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_getgroups_002375cc(GenObj_save_23_arg0_f36ae9 *object)
{
  GenFrame_002375cc frame;
  s32 state;
  GenFp_002375cc_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_002375cc_ptr, GT_LOAD_P(GenVt_002375cc_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a9544, frame.f_1f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_002371e0);
  gen_callee_4df4b3_00383108(object, gen_arru8_004a9590, gt_u32_from_ptr((const void *)gen_func_00237d88));
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9598, gen_func_00236bf4);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_arru8_004a95a0, gen_func_00237cb4);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a95a8, gen_func_002386b8);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a95b0, gen_func_00238930);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_arru8_004a95bc, gen_func_00237be0);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a95c4, gen_func_00237b0c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_arru8_004a95d0, gen_func_00236c40);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a95d8, gen_func_00236cdc);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a95e0, gen_func_002379e8);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a95e8, gen_func_002378c4);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a95f8, gen_func_00236d70);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9600, gen_func_00237220);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a960c, gen_func_002372a8);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9618, gen_func_00238544);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9624, gen_func_00237e8c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9630, gen_func_002374b4);
  gen_callee_9e3c2e_fix560895_003838e8(object, gen_str_004a9644, gen_func_002370d8, gen_func_00236f3c);
  gen_callee_9e3c2e_fix560895_003838e8(object, gen_str_004a964c, gen_func_00237050, gen_func_00237540);
  gen_callee_9e3c2e_fix560895_003838e8(object, gen_str_004a9654, gen_func_00236fc8, gen_func_00237428);
  return gen_callee_9e3c2e_fix560895_003838e8(object, gen_str_004a965c, gen_func_00237160, gen_func_00236b70);
}
