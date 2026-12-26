/* GT PSP EBOOT 0x0027af54 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 fn_str_clearstatic_0027af54(GenObj_26_c_arg0_7473ec *object)
{
  GenFrame_0027af54 frame;
  s32 state;
  GenFp_0027af54_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_0027af54_ptr, GT_LOAD_P(GenVt_0027af54_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_004ad3d8, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  state2 = gen_callee_00272a94();
  if (state2 != 0)
  {
    gen_callee2_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    gen_callee2_00257930(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x38))));
  }
  object->f_38 = state2;
  gen_callee_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_0027bcd0));
  gen_callee_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00279140));
  gen_callee_003838e8(object, gen_arru8_004ad3e0, gt_u32_from_ptr((const void *)gen_func_0027b258), gt_u32_from_ptr((const void *)gen_func_0027b258));
  gen_callee_00383108(object, gen_arru8_004ad3e8, gt_u32_from_ptr((const void *)gen_func_0027b140));
  gen_callee_00383108(object, gen_str_004ad3f0, gt_u32_from_ptr((const void *)gen_func_00278ec8));
  gen_callee_00383108(object, gen_str_004ad400, gt_u32_from_ptr((const void *)gen_func_00278d30));
  gen_callee_00383108(object, gen_str_004ad40c, gt_u32_from_ptr((const void *)gen_func_002786d4));
  gen_callee_00383108(object, gen_str_004ad41c, gt_u32_from_ptr((const void *)gen_func_00278fe8));
  gen_callee_00383108(object, gen_str_004ad42c, gt_u32_from_ptr((const void *)gen_func_0027ab58));
  gen_callee_00383108(object, gen_str_004ad434, gt_u32_from_ptr((const void *)gen_func_0027bbe8));
  gen_callee_00383108(object, gen_str_004ad444, gt_u32_from_ptr((const void *)gen_func_0027a2b0));
  return gen_callee_00383108(object, gen_str_004ad454, gt_u32_from_ptr((const void *)gen_func_002793cc));
}
