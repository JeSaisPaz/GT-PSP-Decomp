/* GT PSP EBOOT 0x000d2048 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d2048_op(GenObj_rem_arg0_0253ca *object, u32 value2, u32 value3)
{
  u32 word;
  u32 result;
  u32 word2;
  word2 = GT_LOAD_P(GenObj_rem_GenObjNest_000d2048_1, object->f_0)->f_28;
  word = GT_LOAD_P(GenObj_rem_GenObjNest_000d2048_1, object->f_0)->f_2c;
  result = gen_callee_0012d2dc((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18), (((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18));
  gen_callee_0033367c(gt_ptr_from_u32(value2), value3, gen_arru8_0049cab4, result);
  return;
}
