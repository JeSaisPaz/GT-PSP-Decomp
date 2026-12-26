/* GT PSP EBOOT 0x0023572c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_complete_0023572c(GenObj_save_23_arg0_77943e *object)
{
  GenFrame_0023572c frame;
  s32 state;
  GenFp_0023572c_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0023572c_ptr, GT_LOAD_P(GenVt_0023572c_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a9378, frame.f_1f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_0023548c);
  gen_callee_4df4b3_00383108(object, gen_str_004a93c8, gt_u32_from_ptr((const void *)gen_func_002352c8));
  gen_callee_9e3c2e_003838e8(object, gen_str_004a93d4, gt_u32_from_ptr((const void *)gen_func_002354cc), gt_u32_from_ptr((const void *)gen_func_002354cc));
  gen_callee_9e3c2e_003838e8(object, gen_str_004a93dc, gt_u32_from_ptr((const void *)gen_func_002355b4), gt_u32_from_ptr((const void *)gen_func_002355b4));
  gen_callee_4df4b3_00383108(object, gen_str_004a93e4, gt_u32_from_ptr((const void *)gen_func_0023527c));
  gen_callee_4df4b3_00383108(object, gen_str_004a93f0, gt_u32_from_ptr((const void *)gen_func_002356a4));
  return gen_callee_4df4b3_00383108(object, gen_arru8_004a9400, gt_u32_from_ptr((const void *)gen_func_00235230));
}
