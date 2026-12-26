/* GT PSP EBOOT 0x00265208 - leaf helper */
#include "gen_bulk2_26_misc.h"

u32 fn_str_writechar_00265208(GenObj_26_misc_arg0_2e6187 *object)
{
  GenFrame_00265208 frame;
  s32 state;
  GenFp_00265208_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00265208_ptr, GT_LOAD_P(GenVt_00265208_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_004ac428, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee_0026c1b8();
  if (handle != 0)
  {
    gen_callee_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  gen_callee_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00265144));
  gen_callee_00386004(object, gen_arru8_004f2f24, gen_code_00264ff4);
  gen_callee_00383108(object, gen_str_004ac434, gt_u32_from_ptr((const void *)gen_func_00265420));
  return gen_callee_00383108(object, gen_str_004ac440, gt_u32_from_ptr((const void *)gen_func_0026533c));
}
