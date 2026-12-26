/* GT PSP EBOOT 0x000597c4 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_000597c4(GenObj_front_04_arg0_e4f582 *value)
{
  void *handle;
  s32 offset;
  offset = 2;
  handle = ((void *) value) + 0x58;
  value->f_4c = 0;
  gen_callee_282950_000a39ac(((void *) value) + 0x50, 0);
  do
  {
    offset = offset + (-1);
    gen_callee_b39473_00093b8c(handle);
    handle = ((void *) handle) + 0x30;
  }
  while (offset != 0);
  handle = ((void *) value) + 0xb8;
  offset = 2;
  do
  {
    offset = offset + (-1);
    gen_callee_b39473_00093b8c(handle);
    handle = ((void *) handle) + 0x30;
  }
  while (offset != 0);
  gen_callee_282950_000a39ac(((void *) value) + 0x120, 0);
  handle = ((void *) value) + 0x128;
  offset = 2;
  do
  {
    offset = offset + (-1);
    gen_callee_b39473_00093b8c(handle);
    handle = ((void *) handle) + 0x30;
  }
  while (offset != 0);
  gen_callee_e835b1_000595e0(value);
  return;
}
