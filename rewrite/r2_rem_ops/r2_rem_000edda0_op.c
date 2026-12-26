/* GT PSP EBOOT 0x000edda0 - leaf helper */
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

void r2_rem_000edda0_op(GenObj_rem_arg0_615d5e *value, u32 value2, GenObj_rem_arg2_d50b73 *object3, u32 value4, u32 value5, u32 value6)
{
  GenObj_rem_000edda0_tmp *entry;
  GenObj_rem_000edda0_ptr *entry2;
  void *handle;
  GenObj_rem_000edda0_tmp3 *entry3;
  GenObj_rem_000edda0_tmp4 *entry4;
  void *handle2;
  void *handle3;
  s32 word;
  u32 sz;
  u32 new_cnt;
  (void) value2;
  if (((object3 == 0) || ((entry = (void *) GT_LOAD_FN(GenVfn_000edda0_1, GT_LOAD_P(GenVt_000edda0_object3, object3->f_0)->f_68)(object3, gt_ptr_from_u32(value2), object3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6)), entry == 0))) || ((entry = (void *) GT_LOAD_FN(GenVfn_000edda0_1, GT_LOAD_P(GenVt_000edda0_object3, object3->f_0)->f_6c)(object3, 0, 0, 0, 0, 0), entry == 0)))
  {
    gen_callee_415935_000edc98(value);
    return;
  }
  gen_callee_50f14d_000edc40(value);
  handle3 = ((GenObj_rem_GenObjNest_000edda0_1 *)(void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000edda0_tmp, value->f_8))) + (4)));
  gen_callee_a875ed_003304e0(handle3);
  word = 1 - GT_LOAD_P(GenObj_rem_000edda0_tmp, value->f_8)->f_2c;
  entry = (void *) GT_LOAD_FN(GenVfn_000edda0_1, GT_LOAD_P(GenVt_000edda0_object3, object3->f_0)->f_2c)(object3, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x8)))) + 0x2c))), 0, 0, 0, 0);
  if (entry != 0)
  {
    entry4 = ((GenObj_rem_000edda0_tmp4 *)(void *)(((u8 *)(((GenObj_rem_GenObjNest_000edda0_1 *)(void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000edda0_tmp, value->f_8))) + (((word * 0x408))))))) + (0x30)));
    entry2 = (void *) GT_LOAD_FN(GenVfn_000edda0_1, GT_LOAD_P(GenVt_000edda0_object3, object3->f_0)->f_2c)(object3, gt_ptr_from_u32(*((u32 *) (((void *) object3) + 0x0))), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x8))), 0, 0, 0);
    sz = GT_LOAD_FN(GtFn_GenVt_000edda0_ptr_f_8, GT_LOAD_P(GenVt_000edda0_ptr, entry2->f_0)->f_8)(entry2);
    new_cnt = entry4->f_404_u32 + ((sz + 3U) >> 2);
    if (0x100U < new_cnt)
    {
      goto label_1;
    }
    handle = (void *) GT_LOAD_FN(GenVfn_000edda0_1, GT_LOAD_P(GenVt_000edda0_ptr, entry2->f_0)->f_c)(entry2, 0, 0, 0, 0, 0);
    gen_callee_00375a88(((u8 *) entry4) + (entry4->f_404 * 4) + 4, handle, sz);
    entry4->f_404_u32 = new_cnt;
  }
  (void) entry;
  label_1:
  entry = (void *) GT_LOAD_FN(GenVfn_000edda0_1, GT_LOAD_P(GenVt_000edda0_object3, object3->f_0)->f_7c)(object3, 0, 0, 0, 0, 0);

  if (entry == 0)
  {
    entry = ((GenObj_rem_000edda0_tmp *)(void *)(((u8 *)(((GenObj_rem_GenObjNest_000edda0_1 *)(void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000edda0_tmp, value->f_8))) + (((word * 0x408))))))) + (0x30)));
    new_cnt = entry->f_404_u32 + 2U;
    if (new_cnt < 0x101U)
    {
      entry3 = (GenObj_rem_000edda0_tmp3 *) (void *) (((u8 *) entry) + (entry->f_404_u32 * 4U));
      entry3->f_4 = 0x10002;
      entry3->f_8 = 0x3c888889;
      entry->f_404_u32 = new_cnt;
    }
  }
  gen_callee_bdf83c_0033057c(handle3);
  return;
}
