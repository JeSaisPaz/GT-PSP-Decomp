/* GT PSP EBOOT 0x00014a04 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_getevent_00014a04(GenObj_front_arg0_d37085 *object)
{
  GenFrame_00014a04 frame;
  s32 state;
  GenFp_00014a04_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_00014a04_ptr, GT_LOAD_P(GenVt_00014a04_object, object->f_0)->f_108);
  gen_callee2_00381eb8(frame.f_1c, gen_str_00494d6c, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  state2 = gen_callee2_00272a94();
  if (state2 != 0)
  {
    gen_callee2_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    gen_callee2_00257930(object->f_38);
  }
  object->f_38 = state2;
  gen_calleefix1_0038450c(object, gen_arru8_004f2f14, gen_func_000166c4);
  gen_callee_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00014064));
  gen_callee_003838e8(object, gen_str_00494dd4, gt_u32_from_ptr((const void *)gen_func_00016208), gt_u32_from_ptr((const void *)gen_func_00016208));
  gen_callee2_00383108(object, gen_str_00494ddc, gt_u32_from_ptr((const void *)gen_func_00014560));
  gen_callee2_00383108(object, gen_str_00494de8, gt_u32_from_ptr((const void *)gen_func_000153e8));
  gen_callee2_00383108(object, gen_str_00494df4, gt_u32_from_ptr((const void *)gen_func_000145f4));
  gen_callee2_00383108(object, gen_str_00494e04, gt_u32_from_ptr((const void *)gen_func_00015170));
  gen_callee2_00383108(object, gen_str_00494e14, gt_u32_from_ptr((const void *)gen_func_0001429c));
  gen_callee2_00383108(object, gen_str_00494e28, gt_u32_from_ptr((const void *)gen_func_00014f28));
  gen_callee2_00383108(object, gen_str_00494e3c, gt_u32_from_ptr((const void *)gen_func_0001400c));
  gen_callee2fix1_00382fb0(object, gen_str_00494e44, gen_func_00014680);
  gen_callee2fix1_00382fb0(object, gen_str_00494e50, gen_func_00014c38);
  gen_callee2fix1_00382fb0(object, gen_str_00494e5c, gen_func_000147ac);
  gen_callee2fix1_00382fb0(object, gen_str_00494e6c, gen_func_0001488c);
  return gen_callee2fix1_00382fb0(object, gen_str_00494e7c, gen_func_00014948);
}
