/* GT PSP EBOOT 0x00290338 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 fn_str_bytestream_00290338(GenObj_26_d_arg0_051f57 *object)
{
  GenFrame_00290338 frame;
  s32 state;
  GenFp_00290338_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00290338_ptr, GT_LOAD_P(GenVt_00290338_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_004ae108, frame.f_1f);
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
  gen_callee_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_0029021c));
  gen_callee_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_0028ff44));
  return gen_callee_00383108(object, gen_arru8_004ae114, gt_u32_from_ptr((const void *)gen_func_0028fe5c));
}
