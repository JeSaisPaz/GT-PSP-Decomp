/* GT PSP EBOOT 0x002b1084 - leaf helper */
#include "r5_up88.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void r5_up88_002b1084(GenObj_up88_arg0_8d250e *source_object)
{
  callee_00257828(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004d1798);
  source_object->f_c = 0;
  source_object->f_10 = 0;
  source_object->f_14 = 0;
  source_object->f_18 = 0;
  source_object->f_1c = 0;
  source_object->f_24 = 0;
  source_object->f_20 = 0;
  GT_STORE_P(source_object->f_2c , gen_arru8_00570fdc);
  source_object->f_38 = 1;
  source_object->f_39 = 0;
  GT_STORE_P(source_object->f_28 , gen_arru8_00570fdc);
  source_object->f_30 = 0;
  source_object->f_34 = 0;
  return;
}
