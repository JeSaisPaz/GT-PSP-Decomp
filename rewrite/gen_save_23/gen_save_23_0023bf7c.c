/* GT PSP EBOOT 0x0023bf7c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_0023bf7c(GenObj_save_23_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ccf70);
  return gen_callee_518b1b_002740b0(object);
}
