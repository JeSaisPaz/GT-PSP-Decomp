/* GT PSP EBOOT 0x00426ed8 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t30_arg2_5f5451 *gen_t30_00426ed8(GenObj_t30_arg2_5f5451 *value, void *value2, GenObj_t30_arg2_5f5451 *value3)
{
  void *handle;
  if (value != value2)
  {
    do
    {
      handle = ((void *) value) + 0xc;
      if (value3 != 0)
      {
        gen_callee_0026572c(value3, value);
        value3->f_4 = value->f_4;
        gen_callee_00272abc(((void *) value3) + 8, ((void *) value) + 8);
      }
      value3 = ((void *) value3) + 0xc;
      value = handle;
    }
    while (handle != value2);
  }
  return value3;
}
