/* GT PSP EBOOT 0x00261658 - leaf helper */
#include "r5_up9.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r5_up9_00261658(float value, GenObj_up9_arg1_d47e1e *object2)
{
  object2->f_4_u8 = 9;
  object2->f_8 = value;
  object2->f_4 = object2->f_4 & 0xff;
  GT_STORE_P(object2->f_0 , gen_tbl_004ce9f8);
  return;
}
