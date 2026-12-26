/* GT PSP EBOOT 0x0022a8cc - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_finalize_0022a8cc(GenObj_save_22_arg0_91c828 *object)
{
  GenFrame_0022a8cc frame;
  s32 state;
  GenFp_0022a8cc_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_0022a8cc_ptr, GT_LOAD_P(GenVt_0022a8cc_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a83bc, frame.f_1f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_00416a40);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a83c8, gen_func_0022a410);
  gen_callee_4df4b3_00383108(object, gen_str_004a83dc, gt_u32_from_ptr((const void *)gen_func_0022ade4));
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a83e8, gen_func_00229fcc);
  gen_callee_4df4b3_00383108(object, gen_str_004a83f4, gt_u32_from_ptr((const void *)gen_func_0022aedc));
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a840c, gen_func_0022a39c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8424, gen_func_0022b1c8);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8440, gen_func_0022a328);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a845c, gen_func_00229fd8);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8468, gen_func_00229fe4);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8474, gen_func_0022b29c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8484, gen_func_0022b34c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8494, gen_func_0022b3fc);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a849c, gen_func_0022b494);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a84ac, gen_func_0022a264);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a84c0, gen_func_0022a128);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a84d0, gen_func_0022b4e8);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a84e0, gen_func_0022b530);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a84f0, gen_func_00229ff8);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8504, gen_func_0022a000);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8518, gen_func_00229ff0);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8524, gen_func_0022b5b0);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8530, gen_func_0022b628);
  gen_callee_4df4b3_00383108(object, gen_str_004a8544, gt_u32_from_ptr((const void *)gen_func_0022b6a0));
  gen_callee_4df4b3_00383108(object, gen_str_004a8550, gt_u32_from_ptr((const void *)gen_func_0022b750));
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8560, gen_func_0022a008);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8570, gen_func_0022a014);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8580, gen_func_0022a660);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a858c, gen_func_0022a6d4);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a85a8, gen_func_0022a0a8);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a85b4, gen_func_0022b800);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a85bc, gen_func_0022b858);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a85c8, gen_func_0022b8a8);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a85dc, gen_func_00229f3c);
  gen_callee_4df4b3_00383108(object, gen_str_004a85f0, gt_u32_from_ptr((const void *)gen_func_0022bb84));
  gen_callee_4df4b3_00383108(object, gen_str_004a8608, gt_u32_from_ptr((const void *)gen_func_0022be90));
  gen_callee_4df4b3_00383108(object, gen_str_004a8624, gt_u32_from_ptr((const void *)gen_func_0022c13c));
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8640, gen_func_0022c418);
  gen_callee_4df4b3_00383108(object, gen_str_004a8658, gt_u32_from_ptr((const void *)gen_func_0022c468));
  gen_callee_4df4b3_00383108(object, gen_str_004a8678, gt_u32_from_ptr((const void *)gen_func_0022c594));
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8698, gen_func_0022c870);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a86ac, gen_func_0022c8c0);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a86c4, gen_func_0022c918);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a86e0, gen_func_00229f60);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a86f8, gen_func_00229f84);
  return gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8710, gen_func_00229fa8);
}
