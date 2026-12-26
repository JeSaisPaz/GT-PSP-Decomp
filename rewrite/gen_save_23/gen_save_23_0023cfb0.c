/* GT PSP EBOOT 0x0023cfb0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_23_0023cfb0(void *value, s32 value2, void *value3)
{
  s32 offset;
  offset = gen_callee_5b2b3c_00417954(value2 + 0x2c, value3);
  if ((value2 + 0x30) == offset)
  {
    gen_callee_b8a9c6_0023cc14(value, gen_arrs32_004f2ed8);
  }
  else
  {
    gen_callee_b1971a_0023cc24(value, offset + 0x14);
  }
  return value;
}
