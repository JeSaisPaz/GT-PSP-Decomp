/* GT PSP EBOOT 0x00316d24 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u8 *gen_r6_sample_00316d24(u8 *object, u16 *object2, s32 value3)
{
  u8 *handle;
  handle = object;
  for (; 0 < value3; value3 = value3 + (-1))
  {
    handle = gen_callee_00316c90(handle, *object2, 1);
    object2 = ((void *) object2) + 2;
  }

  *handle = 0;
  return object;
}
