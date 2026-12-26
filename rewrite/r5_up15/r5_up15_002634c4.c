/* GT PSP EBOOT 0x002634c4 - leaf helper */
#include "r5_up15.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up15_002634c4(GenObj_up15_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ceed0);
  gen_callee_3403e7_002579ec(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cf638);
  return;
}
