/* GT PSP EBOOT 0x0021de6c - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021de6c(GenObj_save_21_arg0_a31912 *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004ba7f8);
  gen_callee_2d1a49_002b4644(((void *) object) + 0x14);
  return;
}
