/* GT PSP EBOOT 0x00378a4c - leaf helper */
#include "gen_bulk2_33_j.h"

s8 *gen_33_j_00378a4c(s8 *object, s8 *object2)
{
  s8 state;
  s32 index;
  state = *object;
  if (state == '\0')
  {
    if ((*object2) == '\0')
    {
      return object;
    }
    object = 0;
  }
  else
    if ((*object2) != '\0')
  {
    do
    {
      if (state == (*object2))
      {
        index = 1;
        while (1)
        {
          if (object2[index] == '\0')
          {
            return object;
          }
          if (object[index] != object2[index])
            break;
          index = index + 1;
        }

      }
      object = ((void *) object) + 1;
      state = *object;
    }
    while (state != '\0');
    object = 0;
  }
  return object;
}
