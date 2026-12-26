/* GT PSP EBOOT 0x0035ae00 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_0035ae00(GenVtObj_33_retry_004d6e40 *object, void *object2)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d6ee0);
  gen_callee_14893a_0047064c(((void *) object) + 4, object2);
  return;
}
