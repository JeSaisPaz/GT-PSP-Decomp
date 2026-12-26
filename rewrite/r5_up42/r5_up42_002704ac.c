/* GT PSP EBOOT 0x002704ac - leaf helper */
#include "r5_up42.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up42_002704ac(GenObj_up42_arg0_a31912 *object, u32 value2, void *value3)
{
  (void) value2;
  gen_callee_b6f6fe_0026e5a0(object, gt_ptr_from_u32(value2));
  GT_STORE_P(object->f_0 , gen_tbl_004cfa18);
  gen_callee_42f86d_00272abc(((void *) object) + 0x14, value3);
  return;
}
