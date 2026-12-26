/* GT PSP EBOOT 0x0032f898 - leaf helper */
#include "gen_bulk2_2c_s.h"

s32 gen_2c_s_0032f898(s32 value)
{
  s32 state;
  s32 *handle;
  s32 offset;
  if (((s32) gen_data_0056525c) < 1)
  {
    offset = -1;
  }
  else
  {
    offset = 0;
    if (((u32) value) != gen_data_0056521c)
    {
      handle = gen_arrs32_00565220;
      do
      {
        offset = offset + 1;
        if (((u32) offset) == gen_data_0056525c)
        {
          return -1;
        }
        state = *handle;
        handle = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) handle)))))))))))) + 4;
      }
      while (state != value);
    }
  }
  return offset;
}
