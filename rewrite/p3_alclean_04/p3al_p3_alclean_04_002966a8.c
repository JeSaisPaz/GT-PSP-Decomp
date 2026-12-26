/* GT PSP EBOOT 0x002966a8 - leaf helper */
#include "p3_alclean_04.h"
Arg0Object_4ff9b6 *p3al_p3_alclean_04_002966a8(Arg0Object_4ff9b6 *value, void *value2)
{
  if (value != value2)
  {
    FUN_002741d4(value, value2);
    if ((((void *) value) + 0x14) != (value2 + 0x14))
    {
      FUN_0042b130(((void *) value) + 0x14, value2 + 0x14);
    }
    value->u8_20 = 0;
  }
  return value;
}
