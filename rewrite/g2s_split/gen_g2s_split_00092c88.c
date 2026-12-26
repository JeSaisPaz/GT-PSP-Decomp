/* GT PSP EBOOT 0x00092c88 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_00092c88(Arg0Object_5f5451 *value)
{
  s32 offset;
  offset = 0;
  do
  {
    offset = offset + 1;
    value->u32_4 = 0;
    value = (void *) (&value->u32_4);
  }
  while (offset != 3);
  return;
}
