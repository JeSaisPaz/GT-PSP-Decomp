/* GT PSP EBOOT 0x003ecf5c - leaf helper */
#include "gen_bulk2_3d_i.h"
#include "../include/gt_fpu.h"

void gen_3d_i_003ecf5c(GenObj_3d_i_arg0_6cd0d7 *object, u32 *object2, GenObj_3d_i_arg2_d84765 *object3)
{
  u32 *handle;
  u32 *handle2;
  GenObj_3d_i_003ecf5c_ptr3 *entry;
  s32 offset;
  for (; ((void *) object) != object2; object = (void *) (&object->f_24))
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
      object3->f_20 = gt_fpu_from_bits(object->f_20);
    }
    object3 = ((void *) object3) + 0x24;
  }

  return;
}
