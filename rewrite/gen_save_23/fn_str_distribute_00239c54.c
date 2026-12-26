/* GT PSP EBOOT 0x00239c54 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_distribute_00239c54(GenObj_save_23_arg0_96b181 *object)
{
  GenFrame_00239c54 frame;
  s32 state;
  GenFp_00239c54_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00239c54_ptr, GT_LOAD_P(GenVt_00239c54_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_2c, gen_arru8_004a98cc, frame.f_2f);
  (*word)(object, frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), &frame.f_30);
  }
  handle = gen_callee_1b2fd9_00272a94();
  if (handle != 0)
  {
    gen_callee_ff2808_00257a08(handle);
  }
  if (GT_LOAD_P(s32, object->f_38) != 0)
  {
    gen_callee_05bdeb_00257930(GT_LOAD_P(s32, object->f_38));
  }
  GT_STORE_P(object->f_38_ptr1 , handle);
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_0023a6bc);
  gen_callee_8e5863_fix3eb484_00386004(object, gen_arru8_004f2f24, gen_func_0023a424);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_arru8_004a9918, gen_func_0023a424);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9920, gen_func_00239a14);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9928, gen_func_0023a350);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_arru8_004a9938, gen_func_0023a250);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a993c, gen_func_0023a02c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9948, gen_func_00239e1c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9954, gen_func_00239940);
  return gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a9964, gen_func_002398f0);
}
