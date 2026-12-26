/* GT PSP EBOOT 0x0021ca68 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021ca68(GenObj_save_21_arg0_added3 *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cc918);
  object->f_1c = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  return;
}
