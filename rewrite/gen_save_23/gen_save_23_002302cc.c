/* GT PSP EBOOT 0x002302cc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002302cc(GenObj_save_23_arg0_e6072a *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cdb20);
  object->f_14 = 0;
  gen_callee_eedbb6_00272aac(((void *) object) + 0x18, gen_arrs32_004f2ed8);
  object->f_20 = 0;
  object->f_1c = 0;
  return;
}
