/* GT PSP EBOOT 0x0027cd88 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 fn_str_methodobject_0027cd88(GenObj_26_c_arg0_515d80 *object)
{
  GenFrame_0027cd88 frame;
  s32 state;
  GenFp_0027cd88_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_0027cd88_ptr, GT_LOAD_P(GenVt_0027cd88_object, object->f_0)->f_108);
  gen_callee_00381eb8(&frame.f_2c, gen_str_004ad574, frame.f_2f);
  (*word)(object, &frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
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
  gen_callee_003838e8(object, gen_arru8_004ad584, gt_u32_from_ptr((const void *)gen_func_0027cbec), gt_u32_from_ptr((const void *)gen_func_0027cbec));
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_0048b1b8));
  frame.f_1c = gen_data_0048b1bc;
  gen_callee_00424510(object, gen_arru8_004f2fc0, &frame.f_20);
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, gen_ptr_0048b1b0));
  frame.f_24 = gen_data_0048b1b4;
  return gen_callee_00424510(object, gen_arru8_004f2f9c, &frame.f_28);
}
