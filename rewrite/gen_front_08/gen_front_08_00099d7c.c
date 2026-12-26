/* GT PSP EBOOT 0x00099d7c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_00099d7c(GenObj_front_08_arg0_cd078c *value)
{
  void *handle;
  handle = ((void *) value) + 0x3698;
  if (value->f_36a0 == 0)
  {
    handle = 0;
  }
  return handle;
}
