/* GT PSP EBOOT 0x0008f1a0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008f1a0(GenObj_front_08_arg0_1bce81 *value)
{
  void *handle;
  void *handle2;
  void *handle3;
  s32 offset;
  offset = 0;
  handle3 = ((void *) value) + 0x38;
  handle2 = ((void *) value) + 0x2d0;
  handle = ((void *) value) + 0x184;
  value->f_8458 = 0;
  value->f_8450 = 0;
  value->f_8454 = 0;
  do
  {
    gen_callee_b4588e_0008fac8(handle3);
    gen_callee_b4588e_0008fac8(handle);
    offset = offset + 1;
    gen_callee_b4588e_0008fac8(handle2);
    handle3 = ((void *) handle3) + 1000;
    handle = ((void *) handle) + 1000;
    handle2 = ((void *) handle2) + 1000;
  }
  while (offset != 4);
  return;
}
