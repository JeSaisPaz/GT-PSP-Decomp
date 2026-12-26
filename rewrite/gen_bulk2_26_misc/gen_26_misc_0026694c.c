/* GT PSP EBOOT 0x0026694c - leaf helper */
#include "gen_bulk2_26_misc.h"

u32 gen_26_misc_0026694c(GenObj_26_misc_arg0_dd9f15 *object)
{
  GenFrame_0026694c frame;
  s32 state;
  GenFp_0026694c_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_0026694c_ptr, GT_LOAD_P(GenVt_0026694c_object, object->f_0)->f_108);
  gen_callee_00381eb8(&frame.f_4c, gen_str_004ac4f4, frame.f_4f);
  (*word)(object, &frame.f_4c);
  if (((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_4c) + (-0xc), &frame.f_50);
  }
  state2 = gen_callee_00272a94();
  if (state2 != 0)
  {
    gen_callee2_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    gen_callee2_00257930(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x38))));
  }
  object->f_38 = state2;
  gen_callee2_0038450c(object, gen_arru8_004f2f14, gen_code_00266b68);
  gen_callee2_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00266308));
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_0048adbc));
  frame.f_1c = gen_data_0048adc0;
  gen_callee_0042041c(object, gen_arru8_004f2fc0, &frame.f_20);
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, gen_ptr_0048adb4));
  frame.f_24 = gen_data_0048adb8;
  gen_callee_0042041c(object, gen_arru8_004f2f9c, &frame.f_28);
  GT_STORE_P(frame.f_30 , GT_LOAD_P(void, gen_ptr_0048adac));
  frame.f_2c = gen_data_0048adb0;
  gen_callee_0042041c(object, gen_arru8_004f2fb8, &frame.f_30);
  GT_STORE_P(frame.f_38 , GT_LOAD_P(void, gen_ptr_0048ada4));
  frame.f_34 = gen_data_0048ada8;
  gen_callee_0042041c(object, gen_arru8_004f2fbc, &frame.f_38);
  GT_STORE_P(frame.f_40 , GT_LOAD_P(void, gen_ptr_0048ad9c));
  frame.f_3c = gen_data_0048ada0;
  gen_callee_0042041c(object, gen_arru8_004f2fa8, &frame.f_40);
  GT_STORE_P(frame.f_48 , GT_LOAD_P(void, gen_ptr_0048ad94));
  frame.f_44 = gen_data_0048ad98;
  gen_callee_0042041c(object, gen_arru8_004f2fb0, &frame.f_48);
  return gen_callee_003838e8(object, gen_str_004ac4fc, gen_code_00265598, gen_code_00265598);
}
