/* GT PSP EBOOT 0x0023aa24 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023aa24(GenObj_save_23_arg0_a31912 *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004ccf70);
  gen_callee_65709b_00332018(((void *) object) + 0x14, 0, 0x82);
  return;
}
