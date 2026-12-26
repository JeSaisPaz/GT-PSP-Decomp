/* GT PSP EBOOT 0x002348ac - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_getvalue_002348ac(GenObj_save_23_arg0_e46216 *object)
{
  GenFrame_002348ac frame;
  s32 state;
  GenFp_002348ac_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_002348ac_ptr, GT_LOAD_P(GenVt_002348ac_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a929c, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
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
  gen_callee_442889_0038450c(object, gen_arru8_004f2f14, gen_code_00417434);
  gen_callee_4adadf_00386004(object, gen_arru8_004f2f24, gen_code_00233d50);
  gen_callee_0114d9_fix02483b_00382fb0(object, gen_str_004a92c4, gen_func_00234170);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a92d0, gen_func_00234304);
  gen_callee_9e3c2e_fix560895_003838e8(object, gen_str_004a92dc, gen_func_00234418, gen_func_00234418);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a92e4, gen_func_00234540);
  return gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a92f0, gen_func_002346e8);
}
