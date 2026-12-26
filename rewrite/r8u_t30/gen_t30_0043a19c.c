/* GT PSP EBOOT 0x0043a19c - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_0043a19c(GenObj_t30_arg2_cd63f9 *object, s32 value2, GenObj_t30_arg2_cd63f9 *object3)
{
  s32 offset;
  u32 word;
  u32 word2;
  word2 = object3->f_4;
  word = object3->f_0;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      object->f_0 = word;
      object->f_4 = word2;
      object = ((void *) object) + 8;
    }
    while (offset != value2);
  }
  return;
}
