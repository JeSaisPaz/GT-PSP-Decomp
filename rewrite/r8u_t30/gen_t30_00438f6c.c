/* GT PSP EBOOT 0x00438f6c - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00438f6c(u32 *object, s32 value2, u32 *object3)
{
  s32 offset;
  u32 word;
  word = *object3;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      *object = word;
      object = ((void *) object) + 4;
    }
    while (offset != value2);
  }
  return;
}
