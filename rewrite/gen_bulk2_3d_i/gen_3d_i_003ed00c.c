/* GT PSP EBOOT 0x003ed00c - leaf helper */
#include "gen_bulk2_3d_i.h"

void gen_3d_i_003ed00c(GenObj_3d_i_arg2_d84765 *object, u32 *object2, GenObj_3d_i_arg2_d84765 *object3)
{
  u32 *handle;
  u32 *handle2;
  GenObj_3d_i_003ed00c_ptr3 *entry;
  s32 offset;
  if (((void *) object) != object2)
  {
    do
    {
      if (object3 != 0)
      {
        offset = 4;
        handle2 = (void *) object;
        entry = (void *) object3;
        do
        {
          offset = offset + (-1);
          entry->f_0 = *handle2;
          handle = ((void *) handle2) + 4;
          handle2 = ((void *) handle2) + 8;
          entry->f_4 = *handle;
          entry = ((void *) entry) + 8;
        }
        while (offset != 0);
        object3->f_20 = object->f_20;
      }
      object = ((void *) object) + 0x24;
      object3 = ((void *) object3) + 0x24;
    }
    while (((void *) object) != object2);
  }
  return;
}
