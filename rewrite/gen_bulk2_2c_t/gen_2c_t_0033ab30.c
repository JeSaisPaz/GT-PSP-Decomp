/* GT PSP EBOOT 0x0033ab30 - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_0033ab30(void *value)
{
  void *handle;
  s32 offset;
  offset = 0x20;
  handle = value;
  do
  {
    offset = offset + (-1);
    gen_callee_0033a73c(handle);
    handle = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) handle)))))))))))) + 0x18;
  }
  while (offset != 0);
  gen_callee_0033aae4(value);
  return;
}
