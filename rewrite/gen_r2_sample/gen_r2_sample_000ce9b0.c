/* GT PSP EBOOT 0x000ce9b0 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_000ce9b0(GenObj_r2_sample_arg0_1db263 *value)
{
  void *handle;
  s32 offset;
  offset = 0x10;
  value->f_8 = 0;
  handle = value;
  do
  {
    handle = ((void *) handle) + 0xc;
    offset = offset + (-1);
    gen_callee_000cdd90(handle);
  }
  while (offset != 0);
  handle = ((void *) value) + 0x14c;
  offset = 0x10;
  do
  {
    offset = offset + (-1);
    gen_callee_000cdd90(handle);
    handle = ((void *) handle) + 0xc;
  }
  while (offset != 0);
  gen_callee2_000cdd90(((void *) value) + 0x20c);
  gen_callee2_000cdd90(((void *) value) + 0x220);
  gen_callee2_000cdd90(((void *) value) + 0x22c);
  handle = ((void *) value) + 0x238;
  offset = 0x10;
  do
  {
    offset = offset + (-1);
    gen_callee_000cdd90(handle);
    handle = ((void *) handle) + 0xc;
  }
  while (offset != 0);
  gen_callee2_000cdd90(((void *) value) + 0x2f8);
  gen_callee_000cdf30(value);
  return;
}
