/* GT PSP EBOOT 0x00280b28 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 fn_str_localvariable_00280b28(GenObj_26_c_arg0_3ce256 *object)
{
  GenFrame_00280b28 frame;
  s32 state;
  GenFp_00280b28_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00280b28_ptr, GT_LOAD_P(GenVt_00280b28_object, object->f_0)->f_108);
  gen_callee_00381eb8(&frame.f_3c, gen_str_004ad76c, frame.f_3f);
  (*word)(object, &frame.f_3c);
  if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
  }
  handle = gen_callee_00258f74();
  if (handle != 0)
  {
    gen_callee_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(void, object->f_38));
  }
  frame.f_1c = gen_data_0048b368;
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_0048b364));
  frame.f_24 = gen_data_0048b360;
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, gen_ptr_0048b35c));
  GT_STORE_P(object->f_38 , handle);
  gen_callee_00426004(object, gen_str_004ad77c, &frame.f_20, &frame.f_28);
  GT_STORE_P(frame.f_30 , GT_LOAD_P(void, gen_ptr_0048b354));
  frame.f_2c = gen_data_0048b358;
  GT_STORE_P(frame.f_38 , GT_LOAD_P(void, gen_ptr_0048b34c));
  frame.f_34 = gen_data_0048b350;
  return gen_callee_00426004(object, gen_str_004ad784, &frame.f_30, &frame.f_38);
}
