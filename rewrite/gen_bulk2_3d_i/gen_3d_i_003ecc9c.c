/* GT PSP EBOOT 0x003ecc9c - leaf helper */
#include "gen_bulk2_3d_i.h"

void gen_3d_i_003ecc9c(GenObj_3d_i_arg0_3478b3 *object, u32 *object2, GenObj_3d_i_arg2_0e669a *object3)
{
  for (; ((void *) object) != object2; object = (void *) (&object->f_8))
  {
    if (object3 != 0)
    {
      object3->f_0 = GenBitsF32(object->f_0);
      object3->f_4 = GenBitsF32(object->f_4);
    }
    object3 = ((void *) object3) + 8;
  }

  return;
}
