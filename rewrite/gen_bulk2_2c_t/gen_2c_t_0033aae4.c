/* GT PSP EBOOT 0x0033aae4 - leaf helper */
#include "gen_bulk2_2c_t.h"

void gen_2c_t_0033aae4(void *value)
{
  s32 offset;
  offset = 0;
  do
  {
    offset = offset + 1;
    gen_callee_0033a714(value);
    value = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value)))))))))))) + 0x18;
  }
  while (offset != 0x20);
  return;
}
