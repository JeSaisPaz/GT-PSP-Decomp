/* GT PSP EBOOT 0x00429c4c - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_t30_00429c4c(void *value, void *value2, void *value3)
{
  void *handle;
  if (value != value2)
  {
    do
    {
      handle = ((void *) value) + 4;
      if (value3 != 0)
      {
        gen_callee2_00272abc(value3, value);
      }
      value3 = ((void *) value3) + 4;
      value = handle;
    }
    while (handle != value2);
  }
  return value3;
}
