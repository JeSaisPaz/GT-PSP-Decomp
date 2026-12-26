/* GT PSP EBOOT 0x00420a38 - leaf helper */
#include "p2r5_b16_01.h"
u8 *p2r5_p2r5_b16_01_00420a38(u8 *object, u8 *object2, u8 *object3)
{
  u8 *aux_ptr;
  if (object != object2)
  {
    aux_ptr = object3 + (object2 - object);
    do
    {
      if (object3 != 0)
      {
        *object3 = *object;
      }
      object3 = object3 + 1;
      object = object + 1;
    }
    while (object3 != aux_ptr);
  }
  return object3;
}
