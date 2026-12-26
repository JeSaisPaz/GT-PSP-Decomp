/* GT PSP EBOOT 0x00006130 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mrendercontrol_00006130(GenObj_front_arg0_86f2ba *object)
{
  GenFrame_00006130 frame;
  s32 state;
  GenFp_00006130_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00006130_ptr, GT_LOAD_P(GenVt_00006130_object, object->f_0)->f_108);
  gen_callee2_00381eb8(frame.f_1c, gen_str_00494254, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee_001fc3b4();
  if (handle != 0)
  {
    gen_callee_00257a08(handle);
  }
  if (GT_LOAD_P(s32, object->f_38) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(s32, object->f_38));
  }
  GT_STORE_P(object->f_38_ptr1 , handle);
  gen_calleefix1_0038450c(object, gen_arru8_004f2f14, gen_func_00006464);
  gen_callee2_00383108(object, gen_str_00494264, gt_u32_from_ptr((const void *)gen_func_00005e90));
  return gen_callee2fix1_00383108(object, gen_arru8_0049426c, gen_func_00005dfc);
}
