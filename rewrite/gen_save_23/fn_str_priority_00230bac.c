/* GT PSP EBOOT 0x00230bac - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_priority_00230bac(GenObj_save_23_arg0_f49135 *object)
{
  GenFrame_00230bac frame;
  s32 state;
  GenFp_00230bac_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00230bac_ptr, GT_LOAD_P(GenVt_00230bac_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a8e80, frame.f_1f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_00230788);
  gen_callee_8e5863_fix3eb484_00386004(object, gen_arru8_004f2f24, gen_func_0023049c);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_004a8e88, gen_func_00230450);
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_arru8_004a8e90, gen_func_00230404);
  gen_callee_9e3c2e_fix560895_003838e8(object, gen_str_004a8e98, gen_func_002307fc, gen_func_002307fc);
  gen_callee_9e3c2e_fix560895_003838e8(object, gen_str_004a8ea0, gen_func_002308c0, gen_func_002308c0);
  return gen_callee_9e3c2e_fix560895_003838e8(object, gen_str_004a8eac, gen_func_002309bc, gen_func_002309bc);
}
