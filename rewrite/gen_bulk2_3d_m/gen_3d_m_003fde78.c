/* GT PSP EBOOT 0x003fde78 - leaf helper */
#include "gen_bulk2_3d_m.h"

void gen_3d_m_003fde78(u8 *object, s32 value2, u8 *object3)
{
  u8 *handle;
  handle = ((void *) object) + value2;
  if (value2 != 0)
  {
    do
    {
      if (object != 0)
      {
        *object = *object3;
      }
      object = ((void *) object) + 1;
    }
    while (handle != object);
  }
  return;
}
