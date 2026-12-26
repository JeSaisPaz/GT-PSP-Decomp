/* GT PSP EBOOT 0x0007e4f8 - leaf helper */
#include "gen_front_06.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007e4f8(GenObj_front_06_arg0_d5602a *value, GenObj_front_06_arg1_dcc0bc *object2)
{
  if (object2 == 0)
  {
    GT_LOAD_P(GenObj_front_06_GenObjNest_0007e4f8_1, value->f_c)->f_16e0 = GT_LOAD_P(GenObj_front_06_GenObjNest_0007e4f8_1, value->f_c)->f_16e0 & 0xffffffef;
    return;
  }
  GT_LOAD_P(GenObj_front_06_GenObjNest_0007e4f8_1, value->f_c)->f_16e0 = GT_LOAD_P(GenObj_front_06_GenObjNest_0007e4f8_1, value->f_c)->f_16e0 | 0x10;
  GT_LOAD_P(GenObj_front_06_GenObjNest_0007e4f8_1, value->f_c)->f_da8 = gt_fpu_bits(object2->f_0);
  GT_LOAD_P(GenObj_front_06_GenObjNest_0007e4f8_1, value->f_c)->f_e60 = object2->f_4;
  GT_LOAD_P(GenObj_front_06_GenObjNest_0007e4f8_1, value->f_c)->f_f18 = object2->f_8;
  GT_LOAD_P(GenObj_front_06_GenObjNest_0007e4f8_1, value->f_c)->f_fd0 = object2->f_c;
  return;
}
