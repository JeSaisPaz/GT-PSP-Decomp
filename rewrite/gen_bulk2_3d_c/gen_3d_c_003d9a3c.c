/* GT PSP EBOOT 0x003d9a3c - leaf helper */
#include "gen_bulk2_3d_c.h"

GenObj_3d_c_arg2_1cc627 *gen_3d_c_003d9a3c(GenObj_3d_c_arg2_1cc627 *object, u8 *object2, GenObj_3d_c_arg2_1cc627 *object3)
{
  GenObj_3d_c_arg2_1cc627 *src = object;
  GenObj_3d_c_arg2_1cc627 *dst = object3;
  GenObj_3d_c_arg2_1cc627 *end = (void *) object2;
  while (src != end)
  {
    if (dst != 0)
    {
      dst->f_0 = src->f_0;
      dst->f_1 = src->f_1;
    }
    src = src + 1;
    dst = dst + 1;
  }
  return dst;
}
