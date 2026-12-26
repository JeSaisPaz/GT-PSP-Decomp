/* GT PSP EBOOT 0x000334a8 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u8 *gen_front02_000334a8(s32 value)
{
  u8 *handle;
  if ((value - 1U) < 7)
  {
    handle = gen_callee_00314a08(value - 1U);
  }
  else
    if ((value - 8U) < 8)
  {
    handle = gen_callee_00314a18(value - 8U);
  }
  else
  {
    handle = gen_callee_00314a28(value);
  }
  if (handle == 0)
  {
    handle = GT_LOAD_P(void, gen_ptr_004d860c);
  }
  return handle;
}
