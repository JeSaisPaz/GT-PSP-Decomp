/* GT PSP EBOOT 0x00262ce4 - leaf helper */
#include "r5_up14.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up14_00262ce4(GenObj_up14_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cee08);
  gen_callee_06b80a_00271a88(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cf638);
  return;
}
