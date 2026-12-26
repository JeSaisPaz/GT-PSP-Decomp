/* GT PSP EBOOT 0x003a7cbc - leaf helper */
#include "r7u_light.h"

void r7u_light_003a7cbc(u32 value, R7uObj_003a7cbc_object2 *object2)
{
  s8 byte;
  s8 byte2;
  (void) value;
  byte = object2->f_0;
  byte2 = r7u_callee_00090d88(value);
  object2->f_0 = byte + byte2;
  return;
}
