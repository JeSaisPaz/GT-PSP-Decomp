/* GT PSP EBOOT 0x00263d04 - leaf helper */
#include "r5_up17.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up17_00263d04(GenObj_up17_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cf010);
  gen_callee_00f46b_00265d68(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cf638);
  return;
}
