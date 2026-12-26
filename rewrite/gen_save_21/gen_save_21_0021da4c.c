/* GT PSP EBOOT 0x0021da4c - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021da4c(GenObj_save_21_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cc808);
  gen_callee_90b781_0021d59c(object);
  return gen_callee_cf9bd4_002740b0(object);
}
