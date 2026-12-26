/* GT PSP EBOOT 0x00043c90 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_class_id_00043c90(GenObj_front_04_arg0_5a4f92 *object)
{
  GenFrame_00043c90 frame;
  s32 state;
  GenFp_00043c90_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_00043c90_ptr, GT_LOAD_P(GenVt_00043c90_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_00498bbc, frame.f_1f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_00044e78);
  gen_callee_4adadf_00386004(object, gen_arru8_004f2f24, gen_code_00042e58);
  gen_callee_4df4b3_00383108(object, gen_str_00498c00, gt_u32_from_ptr((const void *)gen_func_00043088));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498c0c, gt_u32_from_ptr((const void *)gen_func_00044eb8), gt_u32_from_ptr((const void *)gen_func_00044eb8));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498c18, gt_u32_from_ptr((const void *)gen_func_00044fc8), gt_u32_from_ptr((const void *)gen_func_00044fc8));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498c24, gt_u32_from_ptr((const void *)gen_func_000450d8), gt_u32_from_ptr((const void *)gen_func_000450d8));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498c34, gt_u32_from_ptr((const void *)gen_func_000451e8), gt_u32_from_ptr((const void *)gen_func_000451e8));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498c40, gt_u32_from_ptr((const void *)gen_func_000452f8), gt_u32_from_ptr((const void *)gen_func_000452f8));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498c50, gt_u32_from_ptr((const void *)gen_func_00045408), gt_u32_from_ptr((const void *)gen_func_00045408));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498c64, gt_u32_from_ptr((const void *)gen_func_00045518), gt_u32_from_ptr((const void *)gen_func_00045518));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498c74, gt_u32_from_ptr((const void *)gen_func_00045628), gt_u32_from_ptr((const void *)gen_func_00045628));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498c84, gt_u32_from_ptr((const void *)gen_func_00045738), gt_u32_from_ptr((const void *)gen_func_00045738));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498c94, gt_u32_from_ptr((const void *)gen_func_00045848), gt_u32_from_ptr((const void *)gen_func_00045848));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498ca0, gt_u32_from_ptr((const void *)gen_func_0004596c), gt_u32_from_ptr((const void *)gen_func_0004596c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498cac, gt_u32_from_ptr((const void *)gen_func_00045a7c), gt_u32_from_ptr((const void *)gen_func_00045a7c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498cb8, gt_u32_from_ptr((const void *)gen_func_00045b8c), gt_u32_from_ptr((const void *)gen_func_00045b8c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498cc4, gt_u32_from_ptr((const void *)gen_func_00045d4c), gt_u32_from_ptr((const void *)gen_func_00045d4c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498cd8, gt_u32_from_ptr((const void *)gen_func_00045e5c), gt_u32_from_ptr((const void *)gen_func_00045e5c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498ce8, gt_u32_from_ptr((const void *)gen_func_00045f6c), gt_u32_from_ptr((const void *)gen_func_00045f6c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498d00, gt_u32_from_ptr((const void *)gen_func_0004607c), gt_u32_from_ptr((const void *)gen_func_0004607c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498d20, gt_u32_from_ptr((const void *)gen_func_0004618c), gt_u32_from_ptr((const void *)gen_func_0004618c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498d34, gt_u32_from_ptr((const void *)gen_func_0004629c), gt_u32_from_ptr((const void *)gen_func_0004629c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498d44, gt_u32_from_ptr((const void *)gen_func_000463ac), gt_u32_from_ptr((const void *)gen_func_000463ac));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498d50, gt_u32_from_ptr((const void *)gen_func_000464bc), gt_u32_from_ptr((const void *)gen_func_000464bc));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498d58, gt_u32_from_ptr((const void *)gen_func_000465cc), gt_u32_from_ptr((const void *)gen_func_000465cc));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498d60, gt_u32_from_ptr((const void *)gen_func_000466dc), gt_u32_from_ptr((const void *)gen_func_000466dc));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498d6c, gt_u32_from_ptr((const void *)gen_func_000467ec), gt_u32_from_ptr((const void *)gen_func_000467ec));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498d80, gt_u32_from_ptr((const void *)gen_func_000468fc), gt_u32_from_ptr((const void *)gen_func_000468fc));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498d90, gt_u32_from_ptr((const void *)gen_func_00046a0c), gt_u32_from_ptr((const void *)gen_func_00046a0c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498da4, gt_u32_from_ptr((const void *)gen_func_00046b1c), gt_u32_from_ptr((const void *)gen_func_00046b1c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498db4, gt_u32_from_ptr((const void *)gen_func_00046c2c), gt_u32_from_ptr((const void *)gen_func_00046c2c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498dc8, gt_u32_from_ptr((const void *)gen_func_00046d3c), gt_u32_from_ptr((const void *)gen_func_00046d3c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498de0, gt_u32_from_ptr((const void *)gen_func_00046e4c), gt_u32_from_ptr((const void *)gen_func_00046e4c));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498df8, gt_u32_from_ptr((const void *)gen_func_00046f5c), gt_u32_from_ptr((const void *)gen_func_00046f5c));
  gen_callee_4df4b3_00383108(object, gen_str_00498e0c, gt_u32_from_ptr((const void *)gen_func_00043144));
  gen_callee_4df4b3_00383108(object, gen_str_00498e1c, gt_u32_from_ptr((const void *)gen_func_0004706c));
  gen_callee_4df4b3_00383108(object, gen_str_00498e2c, gt_u32_from_ptr((const void *)gen_func_000431e4));
  gen_callee_4df4b3_00383108(object, gen_str_00498e3c, gt_u32_from_ptr((const void *)gen_func_00047148));
  gen_callee_4df4b3_00383108(object, gen_str_00498e50, gt_u32_from_ptr((const void *)gen_func_000432c0));
  gen_callee_4df4b3_00383108(object, gen_str_00498e64, gt_u32_from_ptr((const void *)gen_func_00047224));
  gen_callee_4df4b3_00383108(object, gen_str_00498e74, gt_u32_from_ptr((const void *)gen_func_0004339c));
  gen_callee_4df4b3_00383108(object, gen_str_00498e84, gt_u32_from_ptr((const void *)gen_func_00043580));
  gen_callee_4df4b3_00383108(object, gen_str_00498e90, gt_u32_from_ptr((const void *)gen_func_0004465c));
  gen_callee_4df4b3_00383108(object, gen_str_00498ea8, gt_u32_from_ptr((const void *)gen_func_00044398));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498ec4, gt_u32_from_ptr((const void *)gen_func_00047478), gt_u32_from_ptr((const void *)gen_func_00047478));
  gen_callee_4df4b3_00383108(object, gen_str_00498edc, gt_u32_from_ptr((const void *)gen_func_000435d8));
  gen_callee_4df4b3_00383108(object, gen_str_00498ef0, gt_u32_from_ptr((const void *)gen_func_000436bc));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498f00, gt_u32_from_ptr((const void *)gen_func_000478c0), gt_u32_from_ptr((const void *)gen_func_000478c0));
  gen_callee_4df4b3_00383108(object, gen_arru8_00498f10, gt_u32_from_ptr((const void *)gen_func_000479d0));
  gen_callee_4df4b3_00383108(object, gen_str_00498f18, gt_u32_from_ptr((const void *)gen_func_00047a94));
  gen_callee_4df4b3_00383108(object, gen_str_00498f24, gt_u32_from_ptr((const void *)gen_func_00047b28));
  gen_callee_9e3c2e_003838e8(object, gen_str_00498f3c, gt_u32_from_ptr((const void *)gen_func_00047bbc), gt_u32_from_ptr((const void *)gen_func_00047bbc));
  gen_callee_4df4b3_00383108(object, gen_str_00498f4c, gt_u32_from_ptr((const void *)gen_func_00047ccc));
  gen_callee_4df4b3_00383108(object, gen_str_00498f58, gt_u32_from_ptr((const void *)gen_func_000437a0));
  gen_callee_4df4b3_00383108(object, gen_str_00498f64, gt_u32_from_ptr((const void *)gen_func_0004387c));
  gen_callee_4df4b3_00383108(object, gen_str_00498f78, gt_u32_from_ptr((const void *)gen_func_00047da8));
  gen_callee_4df4b3_00383108(object, gen_str_00498f8c, gt_u32_from_ptr((const void *)gen_func_00043958));
  gen_callee_4df4b3_00383108(object, gen_str_00498fa4, gt_u32_from_ptr((const void *)gen_func_00047e84));
  gen_callee_4df4b3_00383108(object, gen_str_00498fb0, gt_u32_from_ptr((const void *)gen_func_00047f60));
  gen_callee_4df4b3_00383108(object, gen_str_00498fc0, gt_u32_from_ptr((const void *)gen_func_000439b0));
  return gen_callee_4df4b3_00383108(object, gen_str_00498fd0, gt_u32_from_ptr((const void *)gen_func_00043b38));
}
