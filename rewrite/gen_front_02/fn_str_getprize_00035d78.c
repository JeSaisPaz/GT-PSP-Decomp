/* GT PSP EBOOT 0x00035d78 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_getprize_00035d78(GenObj_front02_arg0_e62228 *object)
{
  GenFrame_00035d78 frame;
  s32 state;
  GenFp_00035d78_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_00035d78_ptr, GT_LOAD_P(GenVt_00035d78_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_00497bf8, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  state2 = gen_callee_00272a94();
  if (state2 != 0)
  {
    gen_callee_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    gen_callee_00257930(object->f_38);
  }
  object->f_38 = state2;
  gen_callee2fix1_0038450c(object, gen_arru8_004f2f14, gen_func_00036344);
  gen_callee2_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00035fdc));
  gen_callee_00383108(object, gen_str_00497c3c, gt_u32_from_ptr((const void *)gen_func_00035fdc));
  gen_callee_0038951c(object, gen_str_00497c48, gt_u32_from_ptr((const void *)gen_func_0003516c), 0);
  gen_callee_0038951c(object, gen_str_00497c50, gt_u32_from_ptr((const void *)gen_func_00035204), 0);
  gen_callee_0038951c(object, gen_str_00497c5c, gt_u32_from_ptr((const void *)gen_func_00035298), 0);
  gen_callee_0038951c(object, gen_arru8_00497c6c, gt_u32_from_ptr((const void *)gen_func_0003532c), 0);
  gen_callee_0038951c(object, gen_arru8_00497c74, gt_u32_from_ptr((const void *)gen_func_00035440), 0);
  gen_callee_0038951c(object, gen_str_00497c7c, gt_u32_from_ptr((const void *)gen_func_000354d4), 0);
  gen_callee_0038951c(object, gen_str_00497c8c, gt_u32_from_ptr((const void *)gen_func_00035568), 0);
  gen_callee_0038951c(object, gen_str_00497c98, gt_u32_from_ptr((const void *)gen_func_000355fc), 0);
  gen_callee_00383108(object, gen_str_00497ca8, gt_u32_from_ptr((const void *)gen_func_00035690));
  gen_callee_00383108(object, gen_str_00497cb4, gt_u32_from_ptr((const void *)gen_func_0003576c));
  gen_callee_00383108(object, gen_str_00497cc8, gt_u32_from_ptr((const void *)gen_func_000358d4));
  gen_callee_00383108(object, gen_str_00497cdc, gt_u32_from_ptr((const void *)gen_func_00035968));
  return gen_callee_00383108(object, gen_str_00497cf0, gt_u32_from_ptr((const void *)gen_func_00035a44));
}
