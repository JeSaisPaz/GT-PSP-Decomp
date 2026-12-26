/* GT PSP EBOOT 0x0027e3e4 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_0027e3e4(GenObj_26_c_arg0_ae5caa *object)
{
  GenFrame_0027e3e4 frame;
  s32 state;
  GenFp_0027e3e4_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0027e3e4_ptr, GT_LOAD_P(GenVt_0027e3e4_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_arru8_004ad628, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee2_00272a94();
  if (handle != 0)
  {
    gen_callee_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  gen_callee_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_0027d508));
  gen_callee_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_0027d548));
  gen_callee_00383108(object, gen_arru8_004ad62c, gt_u32_from_ptr((const void *)gen_func_0027d838));
  gen_callee_00383108(object, gen_str_004ad634, gt_u32_from_ptr((const void *)gen_func_0027df34));
  gen_callee_00383108(object, gen_str_004ad63c, gt_u32_from_ptr((const void *)gen_func_0027d5b8));
  gen_callee_00383108(object, gen_str_004ad644, gt_u32_from_ptr((const void *)gen_func_0027e014));
  gen_callee_00383108(object, gen_arru8_004ad64c, gt_u32_from_ptr((const void *)gen_func_0027e170));
  gen_callee_00383108(object, gen_str_004ad654, gt_u32_from_ptr((const void *)gen_func_0027de4c));
  return gen_callee_0038951c(object, gen_arru8_004ad65c, gt_u32_from_ptr((const void *)gen_func_0027d63c), 0);
}
