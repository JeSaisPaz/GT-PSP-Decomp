/* GT PSP EBOOT 0x0026e364 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_0026e364(GenObj_26_b_arg0_3cb9c3 *object)
{
  GenFrame_0026e364 frame;
  s32 state;
  GenFp_0026e364_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0026e364_ptr, GT_LOAD_P(GenVt_0026e364_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_004acac8, frame.f_1f);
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
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    gen_callee2_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  gen_callee_00383108(object, gen_arru8_004acad0, gt_u32_from_ptr((const void *)gen_func_0026df70));
  gen_callee_00383108(object, gen_str_004acad8, gt_u32_from_ptr((const void *)gen_func_0026e10c));
  gen_callee_00383108(object, gen_str_004acae0, gt_u32_from_ptr((const void *)gen_func_0026dec8));
  gen_callee_00383108(object, gen_str_004acae8, gt_u32_from_ptr((const void *)gen_func_0026df1c));
  return gen_callee2_0038951c(object, gen_str_004acaf0, gen_code_0026e4b4, 0);
}
