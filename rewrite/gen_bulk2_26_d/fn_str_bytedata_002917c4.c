/* GT PSP EBOOT 0x002917c4 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 fn_str_bytedata_002917c4(GenVtObj_26_d_0048b80c *object)
{
  GenFrame_002917c4 frame;
  s32 state;
  GenFp_002917c4_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_002917c4_ptr, GT_LOAD_P(GenVt_002917c4_object, object->f_0)->f_108);
  gen_callee_00381eb8(&frame.f_5c, gen_str_004ae1bc, frame.f_5f);
  (*word)(object, &frame.f_5c);
  if (((GT_LOAD_P(u8, frame.f_5c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_5c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_5c) + (-0xc), &frame.f_60);
  }
  state2 = gen_callee_00272a94();
  if (state2 != 0)
  {
    gen_callee_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    gen_callee_00257930(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x38))));
  }
  object->f_38 = state2;
  gen_callee_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_002915f8));
  gen_callee_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00290de0));
  GT_STORE_P(frame.f_18 , GT_LOAD_P(void, gen_ptr_0048b80c));
  frame.f_14 = gen_data_0048b810;
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_0048b804));
  frame.f_1c = gen_data_0048b808;
  gen_callee_00428b68(object, gen_arru8_004ae1c8, &frame.f_18, &frame.f_20);
  frame.f_2c = gen_data_0048b7f8;
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, gen_ptr_0048b7fc));
  frame.f_24 = gen_data_0048b800;
  GT_STORE_P(frame.f_30 , GT_LOAD_P(void, gen_ptr_0048b7f4));
  gen_callee_00428b68(object, gen_str_004ae1d0, &frame.f_28, &frame.f_30);
  GT_STORE_P(frame.f_38 , GT_LOAD_P(void, gen_ptr_0048b7ec));
  frame.f_34 = gen_data_0048b7f0;
  gen_callee_00429520(object, gen_str_004ae1d8, &frame.f_38);
  GT_STORE_P(frame.f_40 , GT_LOAD_P(void, gen_ptr_0048b7e4));
  frame.f_3c = gen_data_0048b7e8;
  gen_callee_00429384(object, gen_str_004ae1e0, &frame.f_40);
  GT_STORE_P(frame.f_48 , GT_LOAD_P(void, gen_ptr_0048b7dc));
  frame.f_44 = gen_data_0048b7e0;
  gen_callee_004291e8(object, gen_arru8_004f2fd0, &frame.f_48);
  GT_STORE_P(frame.f_50 , GT_LOAD_P(void, gen_ptr_0048b7d4));
  frame.f_4c = gen_data_0048b7d8;
  gen_callee_004291e8(object, gen_arru8_004f2fc0, &frame.f_50);
  GT_STORE_P(frame.f_58 , GT_LOAD_P(void, gen_ptr_0048b7cc));
  frame.f_54 = gen_data_0048b7d0;
  return gen_callee_004291e8(object, gen_arru8_004f2f9c, &frame.f_58);
}
