/* GT PSP EBOOT 0x000a5b70 - leaf helper */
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

void r2_rem_000a5b70_op(GenObj_rem_arg0_c444bb *object, GenObj_rem_arg1_da8f50 *value2, u32 value3)
{
  GenFrame_000a5b70 frame;
  GenObj_rem_000a5b70_tmp *entry;
  GenObj_rem_000a5b70_tmp2 *entry2;
  GenObj_rem_000a5b70_tmp3 *entry3;
  float fvalue;
  GT_LOAD_FN(GenVfn_000a5b70_1, GT_LOAD_P(GenVt_000a5b70_object, object->f_0)->f_50)(object, value2, gt_ptr_from_u32(value3));
  entry3 = GT_LOAD_P(GenObj_rem_000a5b70_tmp3, object->f_c);
  if (entry3 != 0)
  {
    entry = GT_LOAD_P(GenObj_rem_000a5b70_tmp, entry3->f_c);
    entry2 = GT_LOAD_P(GenObj_rem_000a5b70_tmp2, entry3->f_8);
    value2->f_4 = object->f_1b4;
    value2->f_8 = object->f_1b8;
    value2->f_c = (s16) object->f_1bc;
    value2->f_e = object->f_1be;
    value2->f_10 = GenBitsF32((u32) entry->f_13fc);
    fvalue = gen_callee_45c6d3_001372f8(entry3, ((void *) value2) + 0x18);
    value2->f_14 = fvalue;
    value2->f_1c = GenMulF((float) entry2->f_736, 0.0078125f);
    value2->f_20 = GenMulF((float) entry2->f_58c, 0.00016276042f);
    value2->f_24 = GenBitsF32((u32) entry2->f_5a0);
    fvalue = gen_callee_25d30a_00137058(entry3, ((void *) value2) + 0x2c);
    value2->f_28 = fvalue;
    fvalue = gen_callee_fee596_00136f20(entry3, frame.f_30);
    value2->f_30 = fvalue;
    value2->f_34 = (float) frame.f_30[0];
    fvalue = gen_callee_f934e5_00136e60(entry3, 0, 0, 0, 0);
    value2->f_38 = fvalue;
  }
  return;
}
