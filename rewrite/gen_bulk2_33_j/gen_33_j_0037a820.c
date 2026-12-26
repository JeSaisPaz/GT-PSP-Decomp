/* GT PSP EBOOT 0x0037a820 - leaf helper */
#include "gen_bulk2_33_j.h"

s32 gen_33_j_0037a820(s8 *object, s8 *object2, s32 value3)
{
  s8 state;
  s32 offset;
  offset = 0;
  if (value3 == 0)
  {
    state = *object2;
    label_1:
    if (state != '\0')
    {
      do
      {
        object2 = ((void *) object2) + 1;
        offset = offset + 1;
      }
      while ((*object2) != '\0');
      return offset;
    }

  }
  else
  {
    state = *object2;
    *object = state;
    while (state != '\0')
    {
      object2 = ((void *) object2) + 1;
      object = ((void *) object) + 1;
      offset = offset + 1;
      state = *object2;
      if (value3 == offset)
        goto label_1;
      *object = state;
    }

  }
  return offset;
}
