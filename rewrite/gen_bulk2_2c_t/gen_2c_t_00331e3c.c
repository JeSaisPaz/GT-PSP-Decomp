/* GT PSP EBOOT 0x00331e3c - leaf helper */
#include "gen_bulk2_2c_t.h"

void *gen_2c_t_00331e3c(void *value, u32 value2)
{
  void *handle;
  handle = gen_callee_00331da0(value2);
  if (handle != 0)
  {
    if (value == 0)
    {
      return handle;
    }
    gen_callee_00375a88(handle, value, value2);
  }
  if (value != 0)
  {
    gen_callee_00331254(value);
  }
  return handle;
}
