/* GT PSP EBOOT 0x000e3bec - leaf helper */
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

void r2_rem_000e3bec_op(GenObj_rem_arg0_f021ec *object)
{
  s32 offset;
  GenObj_rem_000e3bec_ptr *entry;
  GenObj_rem_000e3bec_ptr2 *entry2;
  GenObj_rem_000e3bec_ptr3 *entry3;
  GenObj_rem_000e3bec_fval *entry4;
  void *handle;
  u32 result;
  s32 result2;
  void *handle2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  void *handle3;
  if ((0 < object->f_14) && ((offset = object->f_14 + (-1), object->f_14 = offset, offset == 0)))
  {
    gen_callee_8ff3a7_00113e80(GT_LOAD_P(GenObj_rem_000e3bec_ptr, object->f_0)->f_5c8, 0, 0, 0);
    offset = object->f_1c;
    entry = gen_callee_2329ab_000d8d28(GT_LOAD_P(GenObj_rem_000e3bec_ptr, object->f_0), object->f_10);
    result2 = offset + 1;
    entry2 = gen_callee_42ab6c_000d8d28(GT_LOAD_P(GenObj_rem_000e3bec_ptr, object->f_0), result2);
    entry3 = gen_callee_42ab6c_000d8d28(GT_LOAD_P(GenObj_rem_000e3bec_ptr, object->f_0), offset);
    if (entry2 == 0)
    {
      return;
    }
    GT_LOAD_FN(GenVfn_000e3bec_1, GT_LOAD_P(GenVt_000e3bec_ptr2, entry2->f_0)->f_50)(entry2, 0);
    GT_LOAD_FN(GenVfn_000e3bec_1, GT_LOAD_P(GenVt_000e3bec_ptr2, entry2->f_0)->f_74)(entry2, 1);
    GT_LOAD_FN(GenVfn_000e3bec_2, GT_LOAD_P(GenVt_000e3bec_ptr2, entry2->f_0)->f_5c)(entry2);
    GT_LOAD_FN(GenVfn_000e3bec_1, GT_LOAD_P(GenVt_000e3bec_ptr3, entry3->f_0)->f_50)(entry3, 1);
    GT_LOAD_FN(GenVfn_000e3bec_1, GT_LOAD_P(GenVt_000e3bec_ptr3, entry3->f_0)->f_74)(entry3, 0);
    GT_LOAD_FN(GenVfn_000e3bec_2, GT_LOAD_P(GenVt_000e3bec_ptr3, entry3->f_0)->f_60)(entry3);
    gen_callee_436216_000e3a04(object, offset);
    entry4 = gen_callee_f33a67_000d6788(GT_LOAD_P(GenObj_rem_000e3bec_ptr, object->f_0), object->f_10);
    fvalue = entry4->f_0;
    fvalue2 = gen_callee_68fe7d_000d21e0((void *) (((u8 *) GT_LOAD_P(GenObj_rem_000e3bec_ptr, object->f_0)) + 4), result2);
    if (fvalue2 == 0.0f)
    {
      fvalue2 = 50.0f;
    }
    fvalue2 = GenAddF(fvalue2, fvalue);
    fvalue3 = (float) GT_LOAD_FN(GenVfn_000e3bec_3, GT_LOAD_P(GenVt_000e3bec_ptr, entry->f_0)->f_14)(entry);
    gen_callee_6fd02d_000e398c(fvalue, GenMulF(fvalue3, 0.8f), object, object->f_10);
    gen_callee_6fd02d_000e398c(fvalue2, GenMulF(fvalue3, 0.8f), object, result2);
    handle = gen_callee_98e7f1_000d6788(GT_LOAD_P(GenObj_rem_000e3bec_ptr, object->f_0), result2);
    fvalue = entry4->f_18;
    result = gen_callee_cd0247_000d75c4(GT_LOAD_P(GenObj_rem_000e3bec_ptr, object->f_0));
    gen_callee_84512e_000cc7f0(fvalue2, (float *) handle, (s32) gt_fpu_bits(fvalue), result);
    object->f_18 = 0x78;
    GT_LOAD_FN(GenVfn_000e3bec_1, GT_LOAD_P(GenVt_000e3bec_obj1, ((GenObj_rem_000e3bec_obj1 *) ((void *) GT_LOAD_P(void, object->f_8)))->f_0)->f_80)((void *) GT_LOAD_P(void, object->f_8), result2);
  }
  offset = object->f_18 + (-1);
  if ((object->f_18 < 1) || ((object->f_18 = offset, offset != 0)))
  {
    return;
  }
  entry = gen_callee_657d38_000f4d58(GT_LOAD_P(GenObj_rem_000e3bec_ptr, object->f_0)->f_14c, object->f_10);
  GT_LOAD_FN(GenVfn_000e3bec_1, GT_LOAD_P(GenVt_000e3bec_ptr, entry->f_0)->f_1c)(entry, 0);
  (*(u8 *) (void *) &GT_LOAD_P(GenObj_rem_GenObjNest_000e3bec_2, GT_LOAD_P(GenObj_rem_000e3bec_ptr, object->f_0)->f_618)->f_0) = 1;
  GT_LOAD_FN(GenVfn_000e3bec_1, GT_LOAD_P(GenVt_000e3bec_obj1, ((GenObj_rem_000e3bec_obj1 *) ((void *) GT_LOAD_P(void, object->f_8)))->f_0)->f_7c)((void *) GT_LOAD_P(void, object->f_8), object->f_10);
  return;
}
