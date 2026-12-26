/* GT PSP EBOOT 0x0022f930 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022f930(GenObj_save_22_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cd900);
  return gen_callee_518b1b_002740b0(object);
}
