/* GT PSP EBOOT 0x003b7848 - leaf helper */
#include "gen_bulk2_38_d.h"

GenObj_38_d_arg0_80885a *gen_38_d_003b7848(GenObj_38_d_arg0_80885a *object, u16 *object2, GenObj_38_d_arg0_80885a *object3)
{
  u16 word;
  u16 *handle;
  if (((void *) object) != object2)
  {
    do
    {
      handle = ((void *) object) + 4;
      if (object3 != 0)
      {
        word = object->f_0;
        object3->f_2 = object->f_2;
        object3->f_0 = word;
      }
      object3 = ((void *) object3) + 4;
      object = (void *) handle;
    }
    while (object2 != handle);
  }
  return object3;
}
