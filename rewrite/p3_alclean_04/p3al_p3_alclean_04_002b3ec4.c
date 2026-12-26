/* GT PSP EBOOT 0x002b3ec4 - leaf helper */
#include "p3_alclean_04.h"
void *p3al_p3_alclean_04_002b3ec4(Arg0Object_128351 *value, void *value2)
{
  s32 state;
  void *aux_ptr;
  s32 offset;
  s32 delta;
  s32 status;
  status = value->s32_1480;
  if (0 < status)
  {
    offset = 0;
    delta = 0;
    aux_ptr = value;
    do
    {
      state = FUN_aae9_00331fd8(aux_ptr, value2);
      if (state == 0)
      {
        if (offset < 0)
        {
          return 0;
        }
        return ((u8 *) (((void *) value) + delta)) + 0x80;
      }
      offset = offset + 1;
      delta = delta + 0xa4;
      aux_ptr = ((u8 *) aux_ptr) + 0xa4;
    }
    while (status != offset);
  }
  return 0;
}
