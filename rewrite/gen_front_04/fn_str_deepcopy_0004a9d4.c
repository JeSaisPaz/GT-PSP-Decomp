/* GT PSP EBOOT 0x0004a9d4 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_deepcopy_0004a9d4(GenObj_front_04_arg0_ec8c4e *object)
{
  GenFrame_0004a9d4 frame;
  s32 state;
  GenFp_0004a9d4_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_0004a9d4_ptr, GT_LOAD_P(GenVt_0004a9d4_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_00499198, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  state2 = gen_callee_4ef2fb_00272a94();
  if (state2 != 0)
  {
    gen_callee_7ab760_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    gen_callee_7f1271_00257930(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x38))));
  }
  object->f_38 = state2;
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_0004b47c);
  gen_callee_8e5863_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00049b04));
  gen_callee_4df4b3_00383108(object, gen_str_004991d8, gt_u32_from_ptr((const void *)gen_func_00049a48));
  gen_callee_4df4b3_00383108(object, gen_str_004991e4, gt_u32_from_ptr((const void *)gen_func_000499f0));
  gen_callee_4df4b3_00383108(object, gen_str_004991f0, gt_u32_from_ptr((const void *)gen_func_00049950));
  gen_callee_4df4b3_00383108(object, gen_str_004991fc, gt_u32_from_ptr((const void *)gen_func_00049d14));
  gen_callee_9e3c2e_003838e8(object, gen_arru8_00499210, gt_u32_from_ptr((const void *)gen_func_00049da8), gt_u32_from_ptr((const void *)gen_func_00049da8));
  gen_callee_9e3c2e_003838e8(object, gen_str_00499218, gt_u32_from_ptr((const void *)gen_func_00049ea0), gt_u32_from_ptr((const void *)gen_func_00049ea0));
  gen_callee_9e3c2e_003838e8(object, gen_str_00499224, gt_u32_from_ptr((const void *)gen_func_0004b138), gt_u32_from_ptr((const void *)gen_func_0004b138));
  gen_callee_9e3c2e_003838e8(object, gen_str_00499234, gt_u32_from_ptr((const void *)gen_func_0004afac), gt_u32_from_ptr((const void *)gen_func_0004afac));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049923c, gt_u32_from_ptr((const void *)gen_func_00049f90), gt_u32_from_ptr((const void *)gen_func_00049f90));
  gen_callee_9e3c2e_003838e8(object, gen_str_00499244, gt_u32_from_ptr((const void *)gen_func_0004a088), gt_u32_from_ptr((const void *)gen_func_0004a088));
  gen_callee_9e3c2e_003838e8(object, gen_str_00499250, gt_u32_from_ptr((const void *)gen_func_0004a180), gt_u32_from_ptr((const void *)gen_func_0004a180));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049925c, gt_u32_from_ptr((const void *)gen_func_0004a278), gt_u32_from_ptr((const void *)gen_func_0004a278));
  gen_callee_9e3c2e_003838e8(object, gen_str_00499268, gt_u32_from_ptr((const void *)gen_func_0004a370), gt_u32_from_ptr((const void *)gen_func_0004a370));
  gen_callee_4df4b3_00383108(object, gen_str_0049927c, gt_u32_from_ptr((const void *)gen_func_0004a468));
  gen_callee_4df4b3_00383108(object, gen_str_00499290, gt_u32_from_ptr((const void *)gen_func_000498b0));
  gen_callee_9e3c2e_003838e8(object, gen_str_004992a4, gt_u32_from_ptr((const void *)gen_func_0004a4fc), gt_u32_from_ptr((const void *)gen_func_0004a4fc));
  gen_callee_9e3c2e_003838e8(object, gen_str_004992b0, gt_u32_from_ptr((const void *)gen_func_0004a5f4), gt_u32_from_ptr((const void *)gen_func_0004a5f4));
  gen_callee_9e3c2e_003838e8(object, gen_str_004992c8, gt_u32_from_ptr((const void *)gen_func_0004a6ec), gt_u32_from_ptr((const void *)gen_func_0004a6ec));
  gen_callee_9e3c2e_003838e8(object, gen_str_004992d8, gt_u32_from_ptr((const void *)gen_func_0004a7e4), gt_u32_from_ptr((const void *)gen_func_0004a7e4));
  gen_callee_4df4b3_00383108(object, gen_str_004992e8, gt_u32_from_ptr((const void *)gen_func_0004ad44));
  gen_callee_9e3c2e_003838e8(object, gen_str_004992fc, gt_u32_from_ptr((const void *)gen_func_0004a8dc), gt_u32_from_ptr((const void *)gen_func_0004a8dc));
  gen_callee_4df4b3_00383108(object, gen_str_0049931c, gt_u32_from_ptr((const void *)gen_func_0004981c));
  gen_callee_4df4b3_00383108(object, gen_str_00499324, gt_u32_from_ptr((const void *)gen_func_0004977c));
  return gen_callee_4df4b3_00383108(object, gen_str_00499330, gt_u32_from_ptr((const void *)gen_func_000496a0));
}
