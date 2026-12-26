/* GT PSP EBOOT 0x00235928 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00235928(GenObj_save_23_arg0_a31912 *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004c8730);
  return gen_callee_a47210_004174d8(((void *) object) + 0x14);
}
