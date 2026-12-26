/* GT PSP EBOOT 0x000a132c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000a132c(GenObj_front_08_arg0_a31912 *object)
{
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004bebd0);
  if ((((void *) object) != ((u32 *) 0xffffffc8)) && ((offset = 3, (((void *) object) + 0x38) != (((void *) object) + 0x4b8))))
  {
    object = ((void *) object) + 0x338;
    do
    {
      offset = offset + (-1);
      gen_callee_6047a4_0012e448(object);
      object = ((void *) object) + (-384);
    }
    while (offset != 0);
  }
  return;
}
