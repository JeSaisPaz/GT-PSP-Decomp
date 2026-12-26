/* GT PSP EBOOT 0x00086c24 - leaf helper */
#include "gen_sg2_c4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c4_00086c24(GenObj_sg2_c4_arg0_33f25d *value)
{
  void *handle;
  u8 *handle2;
  s32 offset;
  offset = 0x14;
  handle = value;
  do
  {
    offset = offset + (-1);
    gen_callee_5f1a16_0008686c(handle);
    handle = (void *) (((u8 *) handle) + 0xa8);
  }
  while (offset != 0);
  handle = ((void *) value) + 0xd78;
  offset = 4;
  do
  {
    offset = offset + (-1);
    gen_callee_5f1a16_0008686c(handle);
    handle = (void *) (((u8 *) handle) + 0xa8);
  }
  while (offset != 0);
  handle = ((void *) value) + 0x1018;
  offset = 3;
  do
  {
    offset = offset + (-1);
    gen_callee_5f1a16_0008686c(handle);
    handle = (void *) (((u8 *) handle) + 0xa8);
  }
  while (offset != (-1));
  handle2 = ((void *) value) + 0x12b8;
  offset = 4;
  do
  {
    offset = offset + (-1);
    gen_callee_5f1a16_0008686c(handle2);
    handle2 = (u8 *) (((u8 *) handle2) + 0xa8);
  }
  while (offset != 0);
  value->f_1c34 = 0;
  gen_callee_042906_00086b4c(value, 0);
  return;
}
