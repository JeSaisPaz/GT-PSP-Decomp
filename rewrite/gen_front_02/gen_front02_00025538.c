/* GT PSP EBOOT 0x00025538 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_00025538(GenObj_front02_arg0_3bbd2b *value, s32 *object2)
{
  s32 *handle;
  void *handle2;
  s32 result;
  handle = ((void *) GT_LOAD_P(void, value->f_18)) + 0xc;
  if (handle != object2)
  {
    gen_callee2_00257ad8(handle, *object2);
  }
  handle2 = gen_callee_000254d0(value);
  result = 0;
  if ((*object2) != 0)
  {
    result = (*object2) + 0x18;
  }
  gen_callee_0005afec(handle2, result);
  return;
}
