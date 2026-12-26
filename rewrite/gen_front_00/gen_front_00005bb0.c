/* GT PSP EBOOT 0x00005bb0 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00005bb0(GenObj_front_arg0_4df961 *value, u32 value2)
{
  s32 *handle;
  handle = GT_LOAD_P(void, value->f_118);
  if ((*handle) != 0)
  {
    gen_callee_00165b98(value, ((void *) handle) + 8, ((void *) handle) + 12, ((void *) handle) + 16, ((void *) handle) + 20);
  }
  gen_callee_001a96fc(value2, value);
  return;
}
