/* GT PSP EBOOT 0x0009566c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009566c(GenObj_front_08_arg0_8ec4ba *object, u32 value2)
{
  object->f_4 = value2;
  GT_STORE_P(object->f_0 , gen_tbl_004be2b0);
  return;
}
