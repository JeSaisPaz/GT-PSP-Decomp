/* GT PSP EBOOT 0x0021e3c4 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021e3c4(GenObj_save_21_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ba7f8);
  gen_callee_f033f0_002b46a8(((void *) object) + 0x14);
  gen_callee_cf9bd4_002740b0(object);
  return gen_callee_5f5d22_00257c54(object, 0x18, 4);
}
