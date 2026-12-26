/* GT PSP EBOOT 0x00090848 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00090848(GenObj_front_08_arg0_b0db56 *object, u32 value2, u32 value3)
{
  gen_callee_2e6e26_00094ee8(object);
  object->f_58 = value3;
  GT_STORE_P(object->f_0 , gen_tbl_004bdea0);
  object->f_54 = value2;
  return;
}
