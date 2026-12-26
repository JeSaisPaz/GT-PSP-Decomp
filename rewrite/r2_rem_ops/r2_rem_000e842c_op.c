/* GT PSP EBOOT 0x000e842c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000e842c_op(GenObj_rem_arg0_ba815c *object)
{
  GenFrame_000e842c frame;
  void *handle;
  void *handle2;
  s32 result;
  s32 offset;
  s32 result2;
  gen_callee_65709b_00332018(frame.f_68, 0, 0x40);
  frame.f_48 = GT_LOAD_FN(GenVfn_000e842c_4, GT_LOAD_P(GenVt_000e842c_object, object->f_0)->f_18)(object, 0);
  frame.f_5e = 0xff;
  handle = gen_callee_bdb3e6_0030579c();
  handle2 = gen_callee_3a4870_00305974(handle);
  gen_callee_aa5a2e_00378830(frame.f_5d, handle2, 0x11);
  gen_callee_796db1_00305f98(frame.f_90);
  gen_callee_e686cf_00305528(handle, frame.f_90);
  frame.f_30 = gen_callee_c60cc3_00305530(frame.f_90);
  result = GT_LOAD_FN(GenVfn_000e842c_1, GT_LOAD_P(GenVt_000e842c_obj1, ((GenObj_rem_000e842c_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_68)((void *) GT_LOAD_P(void, object->f_538), (s32) ((s16) object->f_584), gen_str_0049cac0, 0, frame.f_68, 0);
  offset = GT_LOAD_FN(GenVfn_000e842c_2, GT_LOAD_P(GenVt_000e842c_obj1, ((GenObj_rem_000e842c_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_90)(((GenObj_rem_000e842c_obj1 *) ((void *) GT_LOAD_P(void, object->f_538))));
  result2 = GT_LOAD_FN(GenVfn_000e842c_3, GT_LOAD_P(GenVt_000e842c_obj1, ((GenObj_rem_000e842c_obj1 *) ((void *) GT_LOAD_P(void, object->f_538)))->f_0)->f_70)((void *) GT_LOAD_P(void, object->f_538), result);
  gen_callee_a875ed_003304e0(((void *) object) + 0xec);
  ((s32 *) ((u8 *) object + 0x5a8))[offset] = result2;
  ((s32 *) ((u8 *) object + 0x598))[offset] = result;
  gen_callee_bdf83c_0033057c(((void *) object) + 0xec);
  gen_callee_0bd1c5_00305290(frame.f_90);
  return;
}
