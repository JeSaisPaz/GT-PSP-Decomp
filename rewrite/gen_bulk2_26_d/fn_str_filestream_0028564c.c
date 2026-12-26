/* GT PSP EBOOT 0x0028564c - leaf helper */
#include "gen_bulk2_26_d.h"

u32 fn_str_filestream_0028564c(GenObj_26_d_arg0_b2062a *object)
{
  GenFrame_0028564c frame;
  s32 state;
  GenFp_0028564c_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0028564c_ptr, GT_LOAD_P(GenVt_0028564c_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_004ada40, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee_0026d9ac();
  if (handle != 0)
  {
    gen_callee2_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    gen_callee2_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  gen_callee_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00285528));
  return gen_callee_00383108(object, gen_arru8_004ada4c, gt_u32_from_ptr((const void *)gen_func_00285750));
}
