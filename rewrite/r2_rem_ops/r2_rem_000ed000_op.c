/* GT PSP EBOOT 0x000ed000 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

float r2_rem_000ed000_op(float value, u32 index, GenObj_rem_arg2_5fe959 *object, u32 tag)
{
  GenFrame_000ed000 frame;
  GenObj_rem_000ed000_ptr *entry;
  entry = (void *) GT_LOAD_FN(GenVfn_000ed000_1, GT_LOAD_P(GenVt_000ed000_object3, object->f_0)->f_1c)(object, object, gt_ptr_from_u32(tag), value);
  frame.f_80 = 0x44;
  frame.f_7c = 0;
  frame.f_6c = 0;
  frame.f_78 = tag;
  frame.f_74 = index;
  frame.f_70 = value;
  GT_LOAD_FN(GenVfn_000ed000_2, GT_LOAD_P(GenVt_000ed000_ptr, entry->f_0)->f_8)(entry, object, &frame.f_80);
  return gen_callee_50d0e9_00346430(GenNegF(frame.f_4c), frame.f_48);
}
