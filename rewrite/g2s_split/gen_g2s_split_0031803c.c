/* GT PSP EBOOT 0x0031803c - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_0031803c(u32 *object, u32 value2)
{
  if (((s32) value2) < 0)
  {
    *object = 0;
    return;
  }
  do
  {
  }
  while ((*object) != (*object));
  *object = (~(1 << (value2 & 0x1f))) & (*object);
  return;
}
