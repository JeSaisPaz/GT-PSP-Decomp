/* GT PSP EBOOT 0x003ecda0 - leaf helper */
#include "gen_bulk2_3d_i.h"

void gen_3d_i_003ecda0(GenObj_3d_i_arg0_0e669a *object, u32 *object2, GenObj_3d_i_arg0_0e669a *object3)
{
  for (; ((void *) object2) != object; object = ((void *) object) + 8)
  {
    object->f_0 = object3->f_0;
    object->f_4 = object3->f_4;
  }

  return;
}
