/* GT PSP EBOOT 0x0033b360 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

u32 gen_2c_u_nt_0033b360(GenObj_2c_u_nt_arg0_baad00 *value)
{
  s8 *handle;
  s32 offset;
  void *handle2;
  if (value->f_24 == 0)
  {
    return 0;
  }
  offset = 0;
  handle2 = value;
  if (((u8) value->f_20) == '\0')
  {
    do
    {
      offset = offset + 1;
      if (offset == value->f_24)
      {
        return 0;
      }
      handle = ((void *) handle2) + 0x21;
      handle2 = ((void *) handle2) + 1;
    }
    while ((*handle) == '\0');
    if (offset < 0)
    {
      return 0;
    }
    offset = offset * 4;
  }
  else
  {
    offset = 0;
  }
  return *((u32 *) (((void *) value) + offset));
}
