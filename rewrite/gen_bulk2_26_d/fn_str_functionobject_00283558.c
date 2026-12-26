/* GT PSP EBOOT 0x00283558 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 fn_str_functionobject_00283558(GenObj_26_d_arg0_6220e4 *object)
{
  GenFrame_00283558 frame;
  s32 state;
  GenFp_00283558_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00283558_ptr, GT_LOAD_P(GenVt_00283558_object, object->f_0)->f_108);
  gen_callee_00381eb8(&frame.f_2c, gen_str_004ad94c, frame.f_2f);
  (*word)(object, &frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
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
  frame.f_1c = gen_data_0048b4f8;
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_0048b4f4));
  GT_STORE_P(object->f_38 , handle);
  gen_callee_0042653c(object, gen_arru8_004f2fc0, &frame.f_20);
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, gen_ptr_0048b4ec));
  frame.f_24 = gen_data_0048b4f0;
  return gen_callee_0042653c(object, gen_arru8_004f2f9c, &frame.f_28);
}
