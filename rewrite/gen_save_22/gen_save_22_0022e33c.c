/* GT PSP EBOOT 0x0022e33c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_22_0022e33c(GenObj_save_22_arg0_9266ff *value)
{
  void *handle;
  handle = ((void *) value) + 8;
  if (value->f_4 < 1)
  {
    handle = 0;
  }
  return handle;
}
