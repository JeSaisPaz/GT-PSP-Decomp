/* GT PSP EBOOT 0x00066edc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00066edc(u32 value, void *value2)
{
  void *handle;
  s32 state;
  (void) value;
  if (value2 != 0)
  {
    handle = gen_callee_20cc72_00066948(gt_ptr_from_u32(value));
    state = gen_callee_02250e_003778c4(handle, value2);
    if (state == 0)
    {
      return 1;
    }
  }
  return 0;
}
