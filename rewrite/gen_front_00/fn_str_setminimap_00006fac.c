/* GT PSP EBOOT 0x00006fac - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_setminimap_00006fac(GenObj_front_arg0_034d39 *object)
{
  GenFrame_00006fac frame;
  s32 state;
  GenFp_00006fac_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00006fac_ptr, GT_LOAD_P(GenVt_00006fac_object, object->f_0)->f_108);
  gen_callee2_00381eb8(frame.f_1c, gen_str_00494334, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee_00161b18();
  if (handle != 0)
  {
    gen_callee_00257a08(handle);
  }
  if (GT_LOAD_P(s32, object->f_38) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(s32, object->f_38));
  }
  GT_STORE_P(object->f_38_ptr1 , handle);
  gen_calleefix1_0038450c(object, gen_arru8_004f2f14, gen_func_0000753c);
  gen_callee2_00383108(object, gen_str_0049439c, gt_u32_from_ptr((const void *)gen_func_00006d64));
  gen_callee2_00383108(object, gen_str_004943a4, gt_u32_from_ptr((const void *)gen_func_000072d8));
  gen_callee2_00383108(object, gen_arru8_004943ac, gt_u32_from_ptr((const void *)gen_func_00006e0c));
  return gen_callee2fix1_00383108(object, gen_str_004943b0, gen_func_000070f8);
}
