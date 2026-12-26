/* GT PSP EBOOT 0x0008f054 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008f054(GenObj_front_08_arg0_23860c *object)
{
  u8 *handle;
  s32 offset;
  u8 *handle2;
  s32 offset2;
  offset2 = 4;
  handle2 = ((void *) object) + 0x38;
  object->f_2 = 2;
  object->f_3 = 1;
  object->f_0 = 0;
  object->f_1 = 1;
  gen_callee_43eac0_00324dcc(((void *) object) + 4);
  object->f_30 = 0;
  object->f_34 = 0;
  do
  {
    offset = 3;
    handle = handle2;
    do
    {
      offset = offset + (-1);
      gen_callee_ebdba3_0008fac8(handle);
      handle = ((void *) handle) + 0x14c;
    }
    while (offset != 0);
    gen_callee_65709b_00332018(handle2, 0, 0x14c);
    gen_callee_e5cf48_00332018(((void *) handle2) + 0x14c, 0, 0x14c);
    offset2 = offset2 + (-1);
    gen_callee_e5cf48_00332018(((void *) handle2) + 0x298, 0, 0x14c);
    handle2 = ((void *) handle2) + 1000;
  }
  while (offset2 != 0);
  handle2 = ((void *) object) + 0xfd8;
  offset2 = 2;
  do
  {
    offset2 = offset2 + (-1);
    gen_callee_d902fd_0008eba4(handle2);
    handle2 = ((void *) handle2) + 0x26d0;
  }
  while (offset2 != (-1));
  object->f_8460 = 0;
  object->f_8448 = 0;
  object->f_844c = 0;
  object->f_8450 = 0;
  object->f_8454 = 0;
  object->f_8458 = 0;
  object->f_845c = 0;
  return;
}
