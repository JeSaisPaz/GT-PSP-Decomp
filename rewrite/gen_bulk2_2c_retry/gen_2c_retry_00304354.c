/* GT PSP EBOOT 0x00304354 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_00304354(GenObj_2c_retry_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d39e0);
  return gen_callee_ad8094_00324dc4(((void *) object) + 4);
}
