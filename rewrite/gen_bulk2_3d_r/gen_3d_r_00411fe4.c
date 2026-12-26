/* GT PSP EBOOT 0x00411fe4 - leaf helper */
#include "gen_bulk2_3d_r.h"
#include "../include/gt_fpu.h"

GenObj_3d_r_arg0_918f63 *gen_3d_r_00411fe4(GenObj_3d_r_arg0_918f63 *object, u32 *object2, GenObj_3d_r_arg0_918f63 *object3)
{
  float fvalue;
  u32 *handle;
  float fvalue2;
  float fvalue3;
  if (((void *) object) != object2)
  {
    do
    {
      handle = ((void *) object) + 0x2c;
      if (object3 != 0)
      {
        fvalue = gt_fpu_from_bits(object->f_4);
        object3->f_0 = object->f_0;
        object3->f_4 = gt_fpu_bits(fvalue);
        fvalue3 = object->f_8;
        fvalue2 = object->f_c;
        fvalue = object->f_10;
        object3->f_14 = object->f_14;
        object3->f_c = fvalue2;
        object3->f_10 = fvalue;
        object3->f_8 = fvalue3;
        fvalue = object->f_18;
        fvalue3 = object->f_1c;
        fvalue2 = object->f_20;
        object3->f_24 = object->f_24;
        object3->f_1c = fvalue3;
        object3->f_20 = fvalue2;
        object3->f_18 = fvalue;
        object3->f_28 = object->f_28;
      }
      object3 = ((void *) object3) + 0x2c;
      object = (void *) handle;
    }
    while (handle != object2);
  }
  return object3;
}
