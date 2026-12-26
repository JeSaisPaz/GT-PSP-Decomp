/* GT PSP EBOOT 0x00238b7c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00238b7c(GenObj_save_23_arg0_a31912 *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cda10);
  gen_callee_79e11c_00324d34(((void *) object) + 0x14);
  return;
}
