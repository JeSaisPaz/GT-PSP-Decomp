/* GT PSP EBOOT 0x000317a0 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_continuous_000317a0(GenVtObj_front02_004840d4 *object)
{
  GenFrame_000317a0 frame;
  s32 state;
  GenFp_000317a0_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_000317a0_ptr, GT_LOAD_P(GenVt_000317a0_object, object->f_0)->f_108);
  gen_callee_00381eb8(&frame.f_3c, gen_str_004975dc, frame.f_3f);
  (*word)(object, &frame.f_3c);
  if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
  }
  handle = gen_callee_0020b03c();
  if (handle != 0)
  {
    gen_callee2_00257a08(handle);
  }
  if (GT_LOAD_P(s32, object->f_38) != 0)
  {
    gen_callee2_00257930(GT_LOAD_P(s32, object->f_38));
  }
  GT_STORE_P(object->f_38_ptr1 , handle);
  gen_callee2fix1_0038450c(object, gen_arru8_004f2f14, gen_func_00031760);
  gen_callee2_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_000315b4));
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_004840d4));
  frame.f_1c = gen_data_004840d8;
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, gen_ptr_004840cc));
  frame.f_24 = gen_data_004840d0;
  gen_callee_00388958(object, gen_str_004975ec, &frame.f_20, &frame.f_28);
  GT_STORE_P(frame.f_30 , GT_LOAD_P(void, gen_ptr_004840c4));
  frame.f_2c = gen_data_004840c8;
  GT_STORE_P(frame.f_38 , GT_LOAD_P(void, gen_ptr_004840bc));
  frame.f_34 = gen_data_004840c0;
  return gen_callee_003887dc(object, gen_str_004975f4, &frame.f_30, &frame.f_38);
}
