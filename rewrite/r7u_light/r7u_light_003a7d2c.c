/* GT PSP EBOOT 0x003a7d2c - leaf helper */
#include "r7u_light.h"

void r7u_light_003a7d2c(u32 value, R7uObj_003a7d2c_object2 *object2)
{
  s16 half;
  s16 half2;
  (void) value;
  half = object2->f_0;
  half2 = r7u_callee_00090d88(value);
  object2->f_0 = half + half2;
  return;
}
