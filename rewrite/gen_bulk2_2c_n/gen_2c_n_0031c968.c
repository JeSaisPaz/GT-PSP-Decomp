/* GT PSP EBOOT 0x0031c968 - leaf helper */
#include "gen_bulk2_2c_n.h"

s32 gen_2c_n_0031c968(GenObj_2c_n_arg0_c53372 *object, s32 value2)
{
  s32 *handle;
  s32 state;
  s32 offset;
  GenObj_2c_n_0031c968_ptr2 *entry;
  s32 *cursor;
  if (object->f_4 == 0)
  {
    return 0;
  }
  entry = GT_LOAD_P(GenObj_2c_n_0031c968_ptr2, object->f_0);
  cursor = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) entry))))))))))))) + 8;
  if (value2 != entry->f_0)
  {
    offset = 0;
    handle = cursor;
    do
    {
      entry = (void *) handle;
      offset = offset + 1;
      if (((u32) offset) == object->f_4)
      {
        return 0;
      }
      state = *cursor;
      cursor = cursor + 2;
      handle = ((void *) entry) + 8;
    }
    while (value2 != state);
  }
  return entry->f_4;
}
