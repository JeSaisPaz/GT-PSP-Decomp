/* GT PSP EBOOT 0x0046f830 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r8u_sample_0046f830(GenObj_r8u_sample_arg0_9eba0d *object, s8 value2, u32 value3)
{
  s8 *handle;
  u32 state;
  s8 *handle2;
  state = *((u32 *) (((void *) GT_LOAD_P(void, object->f_0)) + (-0xc)));
  if (state <= value3)
  {
    return 0xffffffff;
  }
  handle2 = ((void *) GT_LOAD_P(void, object->f_0)) + value3;
  if ((*handle2) == value2)
  {
    do
    {
      value3 = value3 + 1;
      if (state == value3)
      {
        return 0xffffffff;
      }
      handle = ((void *) handle2) + 1;
      handle2 = ((void *) handle2) + 1;
    }
    while ((*handle) == value2);
  }
  return value3;
}
