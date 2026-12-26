/* GT PSP EBOOT 0x00285b78 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 fn_str_exception_00285b78(GenObj_26_d_arg0_ccd8a9 *object)
{
  GenFrame_00285b78 frame;
  s32 state;
  GenFp_00285b78_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00285b78_ptr, GT_LOAD_P(GenVt_00285b78_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_004adb08, frame.f_1f);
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
  gen_callee_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00285e08));
  gen_callee_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00286034));
  return gen_callee_003838e8(object, gen_str_004adb14, gen_code_00285c9c, gen_code_00285f5c);
}
