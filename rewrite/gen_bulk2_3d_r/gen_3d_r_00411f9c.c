/* GT PSP EBOOT 0x00411f9c - leaf helper */
#include "gen_bulk2_3d_r.h"

void *gen_3d_r_00411f9c(GenObj_3d_r_arg0_dcc0bc *object, u32 *object2, GenObj_3d_r_arg0_dcc0bc *object3)
{
  u32 *handle;
  float fvalue;
  float fvalue2;
  float fvalue3;
  if (((void *) object) != object2)
  {
    do
    {
      handle = ((void *) object) + 0x10;
      if (object3 != 0)
      {
        fvalue2 = object->f_c;
        fvalue = object->f_4;
        fvalue3 = object->f_8;
        object3->f_0 = object->f_0;
        object3->f_4 = fvalue;
        object3->f_8 = fvalue3;
        object3->f_c = fvalue2;
      }
      object3 = ((void *) object3) + 0x10;
      object = (void *) handle;
    }
    while (handle != object2);
  }
  return object3;
}
