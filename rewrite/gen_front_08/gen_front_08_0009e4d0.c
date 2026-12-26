/* GT PSP EBOOT 0x0009e4d0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009e4d0(GenObj_front_08_arg0_402260 *value, s32 value2, s32 value3)
{
  gen_callee_c9c74c_0009e364(value, value2);
  gen_callee_c07108_0009e364(value, value3);
  if (value2 != (-1))
  {
    *((s8 *) (((void *) GT_LOAD_P(void, value->f_c)) + value2)) = (s8) value3;
  }
  if (value3 != (-1))
  {
    *((s8 *) (((void *) GT_LOAD_P(void, value->f_c)) + value3)) = (s8) value2;
  }
  return;
}
