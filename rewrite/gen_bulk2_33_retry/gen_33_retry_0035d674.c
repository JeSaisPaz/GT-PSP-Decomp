/* GT PSP EBOOT 0x0035d674 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 *gen_33_retry_0035d674(GenObj_33_retry_arg0_e722d9 *object)
{
  s32 state;
  u32 *handle;
  s32 *handle2;
  state = gen_callee_48f418_0035d534(object);
  handle = 0;
  if (state != 0)
  {
    state = 0;
    if (object->f_4 == '\0')
    {
      label_1:
      object->f_0 = 0;

    }
    else
    {
      handle = gen_callee_b7d4da_00373d40();
      *handle = 0;
      do
      {
        state = gen_callee_f9a184_00373e28(object->f_0);
        if (state == 0)
          goto label_1;
        handle2 = gen_callee_b7d4da_00373d40();
      }
      while ((*handle2) == 4);
      object->f_0 = 0;
    }
    handle = (void *) object;
    if (state != 0)
    {
      handle = 0;
    }
  }
  return handle;
}
