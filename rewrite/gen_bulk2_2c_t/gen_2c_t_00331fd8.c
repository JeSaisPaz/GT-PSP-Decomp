/* GT PSP EBOOT 0x00331fd8 - leaf helper */
#include "gen_bulk2_2c_t.h"

s32 gen_2c_t_00331fd8(GenObj_2c_t_arg0_2c39a4 *object, u8 *object2)
{
  u8 *handle;
  u8 word;
  u8 offset;
  u32 offset2;
  u32 offset3;
  word = object->f_0;
  offset = *object2;
  do
  {
    offset3 = (u32) word;
    offset2 = (u32) object->f_1;
    if ((offset3 != offset) || ((handle = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object2)))))))))))) + 1, offset3 == 0)))
    {
      return offset3 - offset;
    }
    object2 = object2 + 2;
    word = object->f_2;
  }
  while ((offset2 == (*handle)) && ((offset = *object2, object = (void *) (&object->f_2), offset2 != 0)));
  return offset2 - (*handle);
}
