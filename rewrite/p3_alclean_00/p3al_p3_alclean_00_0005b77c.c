/* GT PSP EBOOT 0x0005b77c - leaf helper */
#include "p3_alclean_00.h"
u32 p3al_p3_alclean_00_0005b77c(void *value, s32 value2)
{
  s8 state;
  LocalView_p3_alclean_00_0005b77c_tmp *object_ptr;
  s32 offset;
  object_ptr = (value + (value2 * 0x50)) + 0x4120;
  if (object_ptr->s8_18 != '\0')
  {
    offset = 0;
    state = object_ptr->s8_4;
    while (1)
    {
      offset = offset + 1;
      if ((state != (-1)) && ((*((s8 *) (((state * 0x50) + value) + 0x4138))) == '\0'))
        break;
      if (offset == 2)
      {
        return 0;
      }
      state = object_ptr->s8_5;
      object_ptr = ((void *) object_ptr) + 1;
    }

  }
  return 1;
}
