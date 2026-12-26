/* GT PSP EBOOT 0x0003e9a0 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_getscore_0003e9a0(GenObj_front02_arg0_889609 *object)
{
  GenFrame_0003e9a0 frame;
  s32 state;
  GenFp_0003e9a0_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_0003e9a0_ptr, GT_LOAD_P(GenVt_0003e9a0_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_00498584, frame.f_1f);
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
  gen_callee2fix1_0038450c(object, gen_arru8_004f2f14, gen_func_0003f330);
  gen_callee_00383108(object, gen_str_004985a8, gt_u32_from_ptr((const void *)gen_func_0003dad0));
  gen_callee_00383108(object, gen_str_004985b4, gt_u32_from_ptr((const void *)gen_func_0003dbd4));
  gen_callee_0038951c(object, gen_str_004985c4, gt_u32_from_ptr((const void *)gen_func_0003dc70), 0);
  gen_callee_0038951c(object, gen_str_004985d0, gt_u32_from_ptr((const void *)gen_func_0003dd04), 0);
  gen_callee_0038951c(object, gen_str_004985dc, gt_u32_from_ptr((const void *)gen_func_0003dd9c), 0);
  gen_callee_0038951c(object, gen_str_004985ec, gt_u32_from_ptr((const void *)gen_func_0003f08c), 0);
  gen_callee_0038951c(object, gen_str_004985fc, gt_u32_from_ptr((const void *)gen_func_0003de34), 0);
  gen_callee_0038951c(object, gen_str_00498604, gt_u32_from_ptr((const void *)gen_func_0003decc), 0);
  gen_callee_0038951c(object, gen_str_00498618, gt_u32_from_ptr((const void *)gen_func_0003df80), 0);
  gen_callee_0038951c(object, gen_str_00498624, gt_u32_from_ptr((const void *)gen_func_0003e018), 0);
  gen_callee_0038951c(object, gen_str_00498634, gt_u32_from_ptr((const void *)gen_func_0003e0b0), 0);
  gen_callee_0038951c(object, gen_str_00498644, gt_u32_from_ptr((const void *)gen_func_0003e148), 0);
  gen_callee_00383108(object, gen_str_00498658, gt_u32_from_ptr((const void *)gen_func_0003e1fc));
  gen_callee_00383108(object, gen_str_0049866c, gt_u32_from_ptr((const void *)gen_func_0003e290));
  gen_callee_00383108(object, gen_str_00498680, gt_u32_from_ptr((const void *)gen_func_0003e324));
  gen_callee_00383108(object, gen_str_00498694, gt_u32_from_ptr((const void *)gen_func_0003e3b8));
  gen_callee_00383108(object, gen_str_004986a4, gt_u32_from_ptr((const void *)gen_func_0003e4d8));
  gen_callee_00383108(object, gen_str_004986b8, gt_u32_from_ptr((const void *)gen_func_0003e604));
  gen_callee_00383108(object, gen_str_004986c8, gt_u32_from_ptr((const void *)gen_func_0003e704));
  gen_callee_00383108(object, gen_str_004986d4, gt_u32_from_ptr((const void *)gen_func_0003e804));
  gen_callee_00383108(object, gen_str_004986e4, gt_u32_from_ptr((const void *)gen_func_0003e908));
  return gen_callee_00383108(object, gen_str_004986f0, gt_u32_from_ptr((const void *)gen_func_0003ecb8));
}
