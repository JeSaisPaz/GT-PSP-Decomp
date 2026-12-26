/* GT PSP EBOOT 0x00033bec - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_getconfig_00033bec(GenObj_front02_arg0_32dcc5 *object)
{
  GenFrame_00033bec frame;
  s32 state;
  GenFp_00033bec_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00033bec_ptr, GT_LOAD_P(GenVt_00033bec_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_00497ab4, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee2_00272a94();
  if (handle != 0)
  {
    gen_callee2_00257a08(handle);
  }
  if (GT_LOAD_P(s32, object->f_38) != 0)
  {
    gen_callee2_00257930(GT_LOAD_P(s32, object->f_38));
  }
  GT_STORE_P(object->f_38_ptr1 , handle);
  gen_callee2fix1_0038450c(object, gen_arru8_004f2f14, gen_func_00033a2c);
  gen_callee_00383108(object, gen_str_00497ac0, gt_u32_from_ptr((const void *)gen_func_00034990));
  gen_callee_00383108(object, gen_str_00497ac8, gt_u32_from_ptr((const void *)gen_func_000347dc));
  gen_callee_00383108(object, gen_str_00497ad4, gt_u32_from_ptr((const void *)gen_func_000341f8));
  gen_calleefix1_00382fb0(object, gen_str_00497ae0, gen_func_00033a6c);
  gen_calleefix1_00382fb0(object, gen_str_00497af0, gen_func_000335e0);
  gen_calleefix1_00382fb0(object, gen_str_00497b00, gen_func_00033aec);
  gen_calleefix1_00382fb0(object, gen_str_00497b0c, gen_func_0003368c);
  gen_calleefix1_00382fb0(object, gen_str_00497b18, gen_func_00033b6c);
  return gen_calleefix1_00382fb0(object, gen_str_00497b28, gen_func_00033738);
}
