/* GT PSP EBOOT 0x0026c820 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 fn_str_streamwriter_0026c820(GenObj_26_b_arg0_3ee2c5 *object)
{
  GenFrame_0026c820 frame;
  s32 state;
  GenFp_0026c820_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0026c820_ptr, GT_LOAD_P(GenVt_0026c820_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_004ac964, frame.f_1f);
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
  gen_callee_00383108(object, gen_str_004ac974, gt_u32_from_ptr((const void *)gen_func_0026c5f8));
  gen_callee_00383108(object, gen_str_004ac97c, gt_u32_from_ptr((const void *)gen_func_0026c4c8));
  return gen_callee2_003838e8(object, gen_str_004ac984, gt_u32_from_ptr((const void *)gen_func_0026c51c), gt_u32_from_ptr((const void *)gen_func_0026c51c));
}
