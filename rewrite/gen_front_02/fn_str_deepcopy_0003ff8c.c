/* GT PSP EBOOT 0x0003ff8c - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_deepcopy_0003ff8c(GenObj_front02_arg0_81d027 *object)
{
  GenFrame_0003ff8c frame;
  s32 state;
  GenFp_0003ff8c_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_0003ff8c_ptr, GT_LOAD_P(GenVt_0003ff8c_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_004987cc, frame.f_1f);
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
  gen_callee2fix1_0038450c(object, gen_arru8_004f2f14, gen_func_00040338);
  gen_callee_00386004(object, gen_arru8_004f2f24, gen_code_0003f40c);
  gen_callee_00383108(object, gen_str_00498820, gt_u32_from_ptr((const void *)gen_func_0003f978));
  gen_callee_00383108(object, gen_str_0049882c, gt_u32_from_ptr((const void *)gen_func_0003f924));
  gen_callee_00383108(object, gen_str_00498838, gt_u32_from_ptr((const void *)gen_func_0003f8d0));
  gen_callee_00383108(object, gen_str_00498850, gt_u32_from_ptr((const void *)gen_func_0003fbd0));
  gen_callee_003838e8(object, gen_str_00498864, gt_u32_from_ptr((const void *)gen_func_0003fd64), gt_u32_from_ptr((const void *)gen_func_0003fd64));
  gen_callee_003838e8(object, gen_str_00498878, gt_u32_from_ptr((const void *)gen_func_0003fdf4), gt_u32_from_ptr((const void *)gen_func_0003f838));
  gen_callee_003838e8(object, gen_str_00498890, gt_u32_from_ptr((const void *)gen_func_0003fe7c), gt_u32_from_ptr((const void *)gen_func_0003f7a0));
  gen_callee_003838e8(object, gen_str_004988a0, gt_u32_from_ptr((const void *)gen_func_0003ff04), gt_u32_from_ptr((const void *)gen_func_0003f708));
  return gen_callee_003838e8(object, gen_str_004988b4, gt_u32_from_ptr((const void *)gen_func_0003f680), gt_u32_from_ptr((const void *)gen_func_0003f5e8));
}
