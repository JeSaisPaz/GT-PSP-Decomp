/* GT PSP EBOOT 0x00314b58 - leaf helper */
#include "gen_bulk2_2c_l.h"

s8 *gen_2c_l_00314b58(s8 *object)
{
  s8 state;
  if (object != 0)
  {
    state = *object;
    while (state != '\0')
    {
      if (state == '.')
      {
        return object;
      }
      if (state == '[')
      {
        return object;
      }
      object = object + 1;
      state = *object;
    }

  }
  return 0;
}
