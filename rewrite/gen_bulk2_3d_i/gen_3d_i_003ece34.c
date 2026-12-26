/* GT PSP EBOOT 0x003ece34 - leaf helper */
#include "gen_bulk2_3d_i.h"

void gen_3d_i_003ece34(GenObj_3d_i_arg0_d84765 *object, u32 *object2, GenObj_3d_i_arg0_d84765 *object3)
{
  u32 *handle;
  u32 *handle2;
  GenObj_3d_i_003ece34_ptr3 *entry;
  s32 offset;
  for (; ((void *) object) != object2; object = ((void *) object) + 0x24)
  {
    offset = 3;
    handle2 = (void *) object3;
    entry = (void *) object;
    do
    {
      offset = offset + (-1);
      entry->f_0 = *handle2;
      handle = ((void *) handle2) + 4;
      handle2 = ((void *) handle2) + 8;
      entry->f_4 = *handle;
      entry = ((void *) entry) + 8;
    }
    while (offset != (-1));
    object->f_20 = object3->f_20;
  }

  return;
}
