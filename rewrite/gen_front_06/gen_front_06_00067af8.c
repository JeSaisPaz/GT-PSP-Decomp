/* GT PSP EBOOT 0x00067af8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00067af8(GenObj_front_06_arg0_2111a3 *value)
{
  s32 *handle;
  handle = ((void *) GT_LOAD_P(void, value->f_4)) + 0x150;
  *handle = (*handle) + (-1);
  return;
}
