/* GT PSP EBOOT 0x000e7410 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void *r2_rem_000e7410_op(GenObj_rem_arg0_0619b8 *value)
{
  GenFrame_000e7410 frame;
  GenObj_rem_000e7410_ptr *entry;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  entry = (void *) (&frame.f_150);
  frame.f_150 = 0xffff;
  while (1)
  {
    entry->f_8 = 0xffff;
    entry->f_10 = 0xffff;
    entry = ((void *) entry) + 2;
    if (((void *) entry) == frame.f_148)
      break;
    entry->f_0 = 0xffff;
  }

  frame.f_138 = 0;
  frame.f_137 = 0;
  frame.f_136 = 0;
  result = GT_LOAD_FN(GenVfn_000e7410_1, GT_LOAD_P(GenVt_000e7410_obj1, ((GenObj_rem_000e7410_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_68)(GT_LOAD_P(void, value->f_538), (s32) value->f_57c, gen_str_0049cad8, 0, &frame.f_150, 1);
  value->f_55c = result;
  result3 = GT_LOAD_FN(GenVfn_000e7410_2, GT_LOAD_P(GenVt_000e7410_obj1, ((GenObj_rem_000e7410_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_70)(GT_LOAD_P(void, value->f_538), result);
  value->f_11c = result3;
  gen_callee_65709b_00332018(frame.f_130, 0, 0x120);
  result4 = GT_LOAD_FN(GenVfn_000e7410_1, GT_LOAD_P(GenVt_000e7410_obj1, ((GenObj_rem_000e7410_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_68)(GT_LOAD_P(void, value->f_538), (s32) value->f_580, gen_str_0049cb14, 0, frame.f_130, 1);
  value->f_558 = result4;
  result2 = GT_LOAD_FN(GenVfn_000e7410_2, GT_LOAD_P(GenVt_000e7410_obj1, ((GenObj_rem_000e7410_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_70)(GT_LOAD_P(void, value->f_538), result4);
  gen_callee_ba592e_000e96f4(value, result2);
  return GT_LOAD_FN(GenVfn_000e7410_3, GT_LOAD_P(GenVt_000e7410_obj1, ((GenObj_rem_000e7410_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_84)(GT_LOAD_P(void, value->f_538), (s32) ((s16) result4));
}
