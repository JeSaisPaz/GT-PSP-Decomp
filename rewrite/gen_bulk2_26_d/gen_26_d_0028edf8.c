/* GT PSP EBOOT 0x0028edf8 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_0028edf8(GenObj_26_d_arg0_cda3b5 *object)
{
  GenFrame_0028edf8 frame;
  s32 state;
  GenFp_0028edf8_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0028edf8_ptr, GT_LOAD_P(GenVt_0028edf8_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_2c, gen_str_004adfdc, frame.f_2f);
  (*word)(object, frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), &frame.f_30);
  }
  handle = gen_callee_00277c7c();
  if (handle != 0)
  {
    gen_callee2_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    gen_callee2_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  gen_callee_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_0028e734));
  gen_callee2_00386004(object, gen_arru8_004f2f24, gen_code_0028ef60);
  gen_callee_00386004(object, gen_arru8_004f2fc0, gt_u32_from_ptr((const void *)gen_func_0028e7b8));
  gen_callee_00386004(object, gen_arru8_004f2f9c, gt_u32_from_ptr((const void *)gen_func_0028e850));
  gen_callee_00386004(object, gen_arru8_004f2fe0, gt_u32_from_ptr((const void *)gen_func_0028e8e8));
  return gen_callee_00386004(object, gen_arru8_004f2f34, gt_u32_from_ptr((const void *)gen_func_0028e8e8));
}
