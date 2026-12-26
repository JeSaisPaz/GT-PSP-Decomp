/* GT PSP EBOOT 0x0023fc18 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023fc18(GenObj_save_23_arg0_960b6f *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b48a8);
  object->f_28 = 0;
  GT_STORE_P(object->f_24 , &object->f_18);
  object->f_18 = 0;
  object->f_1c = 0;
  GT_STORE_P(object->f_20 , &object->f_18);
  GT_STORE_P(object->f_3c , &object->f_30);
  object->f_30 = 0;
  object->f_40 = 0;
  object->f_34 = 0;
  GT_STORE_P(object->f_38 , &object->f_30);
  GT_STORE_P(object->f_44 , gen_arru8_00570fdc);
  return;
}
