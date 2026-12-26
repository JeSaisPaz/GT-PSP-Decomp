/* GT PSP EBOOT 0x000716f0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_06_000716f0(u32 *object, s8 *object2, s8 *object3)
{
  s32 state;
  u32 result;
  void *handle;
  if ((object2 != 0) && ((*object2) == '\0'))
  {
    object2 = 0;
  }
  if (object3 == 0)
  {
    label_1:
    handle = gen_callee_6a5a9e_000672f4(*object);

  }
  else
  {
    handle = 0;
    if ((*object3) == '\0')
    {
      object3 = 0;
      goto label_1;
    }
  }
  if (object2 == 0)
  {
    label_2:
    if (handle != 0)
    {
      return handle;
    }

  }
  else
    if (handle != 0)
  {
    state = gen_callee_c16517_00066950(handle, object2);
    if (state == 0)
    {
      result = *object;
      goto label_3;
    }
    goto label_2;
  }
  result = *object;
  label_3:
  handle = gen_callee_e1507f_000679a4(result, object2, object3);

  return handle;
}
