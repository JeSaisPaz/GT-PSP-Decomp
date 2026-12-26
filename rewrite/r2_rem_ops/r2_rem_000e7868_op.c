/* GT PSP EBOOT 0x000e7868 - leaf helper */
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

void r2_rem_000e7868_op(GenObj_rem_arg0_42a2d8 *object, s32 value2)
{
  GenObj_rem_000e7868_tmp *entry;
  u32 result;
  u32 result2;
  s32 vres;
  result2 = 0;
  vres = GT_LOAD_FN(GenVfn_000e7868_1, GT_LOAD_P(GenVt_000e7868_obj1, ((GenObj_rem_000e7868_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e7868_tmp, object->f_538)))->f_0)->f_90)(((GenObj_rem_000e7868_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e7868_tmp, object->f_538))), gt_ptr_from_u32(value2));
  object->f_522 = (u8) (vres == value2);
  gen_callee_06aaaf_000eb438(object->f_ac, 0x15, 1, 0);
  vres = GT_LOAD_FN(GenVfn_000e7868_1, GT_LOAD_P(GenVt_000e7868_obj1, ((GenObj_rem_000e7868_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e7868_tmp, object->f_538)))->f_0)->f_a0)(((GenObj_rem_000e7868_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e7868_tmp, object->f_538))), 0);
  if (vres == 0)
  {
    entry = (void *) GT_LOAD_P(GenVt_000e7868_object, object->f_0);
  }
  else
  {
    GT_LOAD_FN(GenVfn_000e7868_2, GT_LOAD_P(GenVt_000e7868_obj1, ((GenObj_rem_000e7868_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e7868_tmp, object->f_538)))->f_0)->f_84)((void *) GT_LOAD_P(GenObj_rem_000e7868_tmp, object->f_538), (s32) ((s16) object->f_558));
    GT_LOAD_FN(GenVfn_000e7868_2, GT_LOAD_P(GenVt_000e7868_obj1, ((GenObj_rem_000e7868_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e7868_tmp, object->f_538)))->f_0)->f_84)((void *) GT_LOAD_P(GenObj_rem_000e7868_tmp, object->f_538), (s32) ((s16) object->f_55c));
    GT_LOAD_FN(GenVfn_000e7868_2, GT_LOAD_P(GenVt_000e7868_obj1, ((GenObj_rem_000e7868_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e7868_tmp, object->f_538)))->f_0)->f_58)((void *) GT_LOAD_P(GenObj_rem_000e7868_tmp, object->f_538), object->f_a8);
    entry = (void *) GT_LOAD_P(GenVt_000e7868_object, object->f_0);
  }
  entry = (void *) GT_LOAD_FN(GenVfn_000e7868_3, GT_LOAD_P(GenVt_000e7868_object, object->f_0)->f_50)(object, value2);
  if (entry != 0)
  {
    result2 = entry->f_38;
  }
  result = gen_callee_c3ba9f_0030579c();
  gen_callee_3df508_00305fa0(result, result2);
  return;
}
