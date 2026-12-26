/* GT PSP EBOOT 0x0038996c - leaf helper */
#include "gen_sg2_c6.h"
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

void *fn_str_basic_string_basic_string_0038996c(u32 *object, s32 *object2, u32 value3, u32 value4)
{
  GenFrame_0038996c frame;
  u32 state;
  void *handle;
  u8 *cursor;
  cursor = (u8 *)(__INTPTR_TYPE__) (*object2);
  if ((*((u32 *) (cursor + (-0xc)))) < value3)
  {
    gen_callee_61df07_00356edc(gen_str_004983cc);
  }
  state = (*((u32 *) (cursor + (-0xc)))) - value3;
  if (state <= value4)
  {
    value4 = state;
  }
  handle = gen_callee_f5dda0_003898b4(cursor + value3, (value3 + cursor) + (s32) value4, frame.f_20);
  *object = (u32)(__INTPTR_TYPE__) handle;
  return handle;
}
