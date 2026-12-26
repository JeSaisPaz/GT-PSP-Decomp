/* GT PSP EBOOT 0x00331ddc - leaf helper */
#include "gen_bulk2_2c_t.h"

void *gen_2c_t_00331ddc(s32 value, s32 value2)
{
  void *handle;
  handle = gen_callee_00331da0(value * value2);
  if (handle != 0)
  {
    gen_callee_00332018(handle, 0, value * value2);
  }
  return handle;
}
