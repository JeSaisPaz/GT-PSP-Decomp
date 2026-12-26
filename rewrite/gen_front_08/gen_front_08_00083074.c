/* GT PSP EBOOT 0x00083074 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00083074(GenObj_front_08_arg0_52147a *object, u32 value2)
{
  GT_STORE_P(object->f_0 , gen_tbl_004bd860);
  object->f_4 = value2;
  object->f_8 = 1;
  object->f_c = 0;
  return;
}
