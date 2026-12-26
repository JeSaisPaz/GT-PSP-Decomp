/* GT PSP EBOOT 0x0023c37c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mgameport_0023c37c(GenObj_save_23_arg0_6b117c *object)
{
  GenFrame_0023c37c frame;
  s32 state;
  GenFp_0023c37c_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0023c37c_ptr, GT_LOAD_P(GenVt_0023c37c_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a9a50, frame.f_1f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_0023c294);
  gen_callee_4df4b3_00383108(object, gen_str_004a9a94, gt_u32_from_ptr((const void *)gen_func_0023b7ac));
  gen_callee_9e3c2e_003838e8(object, gen_str_004a9a9c, gt_u32_from_ptr((const void *)gen_func_0023bc30), gt_u32_from_ptr((const void *)gen_func_0023ca54));
  gen_callee_753dff_0038951c(object, gen_str_004a9aa8, gt_u32_from_ptr((const void *)gen_func_0023bcb0), 0);
  gen_callee_753dff_0038951c(object, gen_str_004a9ab0, gt_u32_from_ptr((const void *)gen_func_0023bd58), 0);
  gen_callee_753dff_0038951c(object, gen_arru8_004a9ab8, gt_u32_from_ptr((const void *)gen_func_0023be08), 0);
  gen_callee_0114d9_fix02483b_00382fb0(object, gen_str_004a9ac0, gen_func_0023b6c4);
  return gen_callee_0114d9_fix02483b_00382fb0(object, gen_str_004a9ad8, gen_func_0023b258);
}
