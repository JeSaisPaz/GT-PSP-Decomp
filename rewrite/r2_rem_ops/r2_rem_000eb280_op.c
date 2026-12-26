/* GT PSP EBOOT 0x000eb280 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000eb280_op(GenObj_rem_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004bfa38);
  return gen_callee_00304340(object);
}
