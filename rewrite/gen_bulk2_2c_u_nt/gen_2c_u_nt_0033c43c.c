/* GT PSP EBOOT 0x0033c43c - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

u32 gen_2c_u_nt_0033c43c(s32 value, void *value2)
{
  void *handle;
  gen_callee_003304e0(value + 300);
  handle = gen_callee_0033b2b8(value + 0x8dc);
  if (handle != 0)
  {
    gen_callee_0033a7fc(value2, handle);
  }
  gen_callee_0033057c(value + 300);
  return (u8) (handle != 0);
}
