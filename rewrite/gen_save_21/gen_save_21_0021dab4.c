/* GT PSP EBOOT 0x0021dab4 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021dab4(GenObj_save_21_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cc808);
  gen_callee_90b781_0021d59c(object);
  gen_callee_cf9bd4_002740b0(object);
  return gen_callee_5f5d22_00257c54(object, 0x20, 4);
}
