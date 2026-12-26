/* GT PSP EBOOT 0x003ed11c - leaf helper */
#include "gen_bulk2_3d_i.h"

void gen_3d_i_003ed11c(GenObj_3d_i_arg0_0e669a *object, s32 value2, GenObj_3d_i_arg0_0e669a *object3)
{
  s32 offset;
  offset = 0;
  if (value2 != 0)
  {
    do
    {
      offset = offset + 1;
      if (object != 0)
      {
        object->f_0 = object3->f_0;
        object->f_4 = object3->f_4;
      }
      object = ((void *) object) + 8;
    }
    while (value2 != offset);
  }
  return;
}
