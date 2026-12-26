/* GT PSP EBOOT 0x000a13e4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000a13e4(GenObj_front_08_arg0_a31912 *object)
{
  u32 *handle;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004bebd0);
  if ((((void *) object) != ((u32 *) 0xffffffc8)) && ((offset = 3, (((void *) object) + 0x38) != (((void *) object) + 0x4b8))))
  {
    handle = ((void *) object) + 0x338;
    do
    {
      offset = offset + (-1);
      gen_callee_6047a4_0012e448(handle);
      handle = ((void *) handle) + (-384);
    }
    while (offset != 0);
  }
  gen_callee_b738e8_00360654(object);
  return;
}
