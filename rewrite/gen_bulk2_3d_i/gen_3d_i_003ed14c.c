/* GT PSP EBOOT 0x003ed14c - leaf helper */
#include "gen_bulk2_3d_i.h"

void *gen_3d_i_003ed14c(GenObj_3d_i_arg2_0e669a *object, u32 *object2, GenObj_3d_i_arg2_0e669a *object3)
{
  u32 *handle;
  if (((void *) object) != object2)
  {
    do
    {
      handle = ((void *) object) + 8;
      if (object3 != 0)
      {
        object3->f_0 = object->f_0;
        object3->f_4 = object->f_4;
      }
      object3 = ((void *) object3) + 8;
      object = (void *) handle;
    }
    while (object2 != handle);
  }
  return object3;
}
