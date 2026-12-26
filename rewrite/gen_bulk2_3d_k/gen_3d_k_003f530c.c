/* GT PSP EBOOT 0x003f530c - leaf helper */
#include "gen_bulk2_3d_k.h"

void gen_3d_k_003f530c(GenObj_3d_k_arg2_cd63f9 *object, s32 value2, GenObj_3d_k_arg2_cd63f9 *object3)
{
  u32 word;
  s32 offset;
  offset = 0;
  if (0 < value2)
  {
    do
    {
      offset = offset + 1;
      if (object != 0)
      {
        word = object3->f_4;
        object->f_0 = object3->f_0;
        object->f_4 = word;
      }
      object = ((void *) object) + 8;
    }
    while (value2 != offset);
  }
  return;
}
