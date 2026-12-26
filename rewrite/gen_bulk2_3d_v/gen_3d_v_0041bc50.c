/* GT PSP EBOOT 0x0041bc50 - leaf helper */
#include "gen_bulk2_3d_v.h"

GenObj_3d_v_arg0_5f8e73 *gen_3d_v_0041bc50(GenObj_3d_v_arg0_5f8e73 *object, u32 *object2, GenObj_3d_v_arg0_5f8e73 *object3)
{
  u32 word;
  u32 word2;
  u32 *handle;
  if (((void *) object) != object2)
  {
    do
    {
      handle = ((void *) object) + 0xc;
      if (object3 != 0)
      {
        word = object->f_0;
        word2 = object->f_4;
        object3->f_8 = object->f_8;
        object3->f_0 = word;
        object3->f_4 = word2;
      }
      object3 = ((void *) object3) + 0xc;
      object = (void *) handle;
    }
    while (object2 != handle);
  }
  return object3;
}
