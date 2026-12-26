/* GT PSP EBOOT 0x0026d844 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 fn_str_streamreader_0026d844(GenObj_26_b_arg0_b3e88b *object)
{
  GenFrame_0026d844 frame;
  s32 state;
  GenFp_0026d844_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0026d844_ptr, GT_LOAD_P(GenVt_0026d844_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_004aca24, frame.f_1f);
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
  gen_callee_00383108(object, gen_arru8_004aca34, gt_u32_from_ptr((const void *)gen_func_0026d370));
  gen_callee_00383108(object, gen_str_004aca3c, gt_u32_from_ptr((const void *)gen_func_0026cf80));
  gen_callee_00383108(object, gen_arru8_004aca44, gt_u32_from_ptr((const void *)gen_func_0026d50c));
  gen_callee_00383108(object, gen_str_004aca48, gt_u32_from_ptr((const void *)gen_func_0026cfd4));
  gen_callee_00383108(object, gen_arru8_004aca50, gt_u32_from_ptr((const void *)gen_func_0026d594));
  return gen_callee2_003838e8(object, gen_str_004aca58, gt_u32_from_ptr((const void *)gen_func_0026d294), gt_u32_from_ptr((const void *)gen_func_0026d294));
}
