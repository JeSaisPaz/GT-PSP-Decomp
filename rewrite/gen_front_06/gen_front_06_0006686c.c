/* GT PSP EBOOT 0x0006686c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006686c(GenObj_front_06_arg0_a31912 *object, u32 value2, u32 value3, float fvalue4)
{
  (void) fvalue4;
  (void) value3;
  (void) value2;
  GT_STORE_P(object->f_0 , gen_tbl_004bb710);
  gen_callee_9b33cd_00078644(((void *) object) + 0x64);
  return;
}
