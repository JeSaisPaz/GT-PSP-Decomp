/* GT PSP EBOOT 0x00094230 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00094230(void)
{
  s32 offset;
  offset = gen_callee_3518dd_000ad3c4();
  return (offset + 0xfU) & 0xfffffff0;
}
