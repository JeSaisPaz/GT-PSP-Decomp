/* GT PSP EBOOT 0x0008ef74 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008ef74(s32 value, s32 value2, void *value3)
{
  u32 state;
  state = gen_callee_0fe562_00331f60(value3);
  if (state < 0x7f)
  {
    gen_callee_53d216_00377b6c(((value2 * 0x80) + value) + 0x230c, value3);
    return;
  }
  return;
}
