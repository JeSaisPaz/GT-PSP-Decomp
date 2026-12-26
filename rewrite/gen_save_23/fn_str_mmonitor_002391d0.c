/* GT PSP EBOOT 0x002391d0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mmonitor_002391d0(GenObj_save_23_arg0_729114 *object)
{
  GenFrame_002391d0 frame;
  s32 state;
  GenFp_002391d0_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_002391d0_ptr, GT_LOAD_P(GenVt_002391d0_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a9754, frame.f_1f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_002390a4);
  gen_callee_4df4b3_00383108(object, gen_arru8_004a9760, gt_u32_from_ptr((const void *)gen_func_00239018));
  gen_callee_4df4b3_00383108(object, gen_str_004a9768, gt_u32_from_ptr((const void *)gen_func_00238fcc));
  gen_callee_4df4b3_00383108(object, gen_str_004a9770, gt_u32_from_ptr((const void *)gen_func_00238f80));
  gen_callee_4df4b3_00383108(object, gen_arru8_004a9778, gt_u32_from_ptr((const void *)gen_func_00238f34));
  gen_callee_4df4b3_00383108(object, gen_arru8_004a9780, gt_u32_from_ptr((const void *)gen_func_00238ee8));
  gen_callee_4df4b3_00383108(object, gen_str_004a9788, gt_u32_from_ptr((const void *)gen_func_00238e9c));
  gen_callee_4df4b3_00383108(object, gen_str_004a9790, gt_u32_from_ptr((const void *)gen_func_00238e50));
  gen_callee_4df4b3_00383108(object, gen_str_004a9798, gt_u32_from_ptr((const void *)gen_func_00238e04));
  return gen_callee_4df4b3_00383108(object, gen_str_004a97a0, gt_u32_from_ptr((const void *)gen_func_00238db8));
}
