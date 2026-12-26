/* GT PSP EBOOT 0x00230244 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00230244(u8 *value, u32 *object2)
{
  if (((void *) (value + 0x18)) == object2)
  {
    return;
  }
  gen_callee_421647_00257ad8(value + 0x18, *object2);
  return;
}
