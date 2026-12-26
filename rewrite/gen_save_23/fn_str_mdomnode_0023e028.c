/* GT PSP EBOOT 0x0023e028 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mdomnode_0023e028(GenObj_save_23_arg0_2f3f2e *object)
{
  GenFrame_0023e028 frame;
  s32 state;
  GenFp_0023e028_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_0023e028_ptr, GT_LOAD_P(GenVt_0023e028_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_004a9bfc, frame.f_1f);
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
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_0023f248);
  gen_callee_4df4b3_00383108(object, gen_str_004a9c74, gt_u32_from_ptr((const void *)gen_func_0023dba8));
  gen_callee_4df4b3_00383108(object, gen_str_004a9c84, gt_u32_from_ptr((const void *)gen_func_0023dcb0));
  gen_callee_4df4b3_00383108(object, gen_str_004a9c94, gt_u32_from_ptr((const void *)gen_func_0023db28));
  gen_callee_4df4b3_00383108(object, gen_str_004a9ca4, gt_u32_from_ptr((const void *)gen_func_0023de4c));
  gen_callee_4df4b3_00383108(object, gen_str_004a9cb4, gt_u32_from_ptr((const void *)gen_func_0023f724));
  gen_callee_4df4b3_00383108(object, gen_str_004a9cbc, gt_u32_from_ptr((const void *)gen_func_0023f398));
  gen_callee_4df4b3_00383108(object, gen_arru8_004a9ccc, gt_u32_from_ptr((const void *)gen_func_0023ee10));
  gen_callee_4df4b3_00383108(object, gen_str_004a9cd4, gt_u32_from_ptr((const void *)gen_func_0023ee10));
  gen_callee_753dff_0038951c(object, gen_str_004a9ce0, gt_u32_from_ptr((const void *)gen_func_0023d7a4), 0);
  gen_callee_753dff_0038951c(object, gen_str_004a9ce8, gt_u32_from_ptr((const void *)gen_func_0023d63c), 0);
  return gen_callee_9e3c2e_003838e8(object, gen_str_004a9cf0, gt_u32_from_ptr((const void *)gen_func_0023df4c), gt_u32_from_ptr((const void *)gen_func_0023d824));
}
