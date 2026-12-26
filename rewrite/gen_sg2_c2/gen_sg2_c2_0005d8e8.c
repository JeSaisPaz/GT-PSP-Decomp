/* GT PSP EBOOT 0x0005d8e8 - leaf helper */
#include "gen_sg2_c2.h"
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

void gen_sg2_c2_0005d8e8(GenObj_sg2_c2_arg0_f75727 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  u16 *handle;
  void *cursor;
  GenObj_sg2_c2_0005d8e8_tmp2 *entry;
  gen_callee_8504eb_00087208(value->f_5b8);
  gen_callee_a9cf46_000d6fbc(value->f_5ac, GT_LOAD_P(void, value->f_5b8_ptr));
  if (value2 == '\x01')
  {
    gen_callee_4682b0_0008d534(((void *) value) + 0x3f80);
  }
  entry = 0;
  cursor = ((void *) value) + 0x608;
  do
  {
    entry = ((void *) entry) + 1;
    gen_callee_042906_00086b4c(cursor, 0);
    cursor = cursor + 0x1c38;
  }
  while (entry != ((void *) 2));
  cursor = 0;
  handle = (void *) (((void *) value) + 0x3e84);
  do
  {
    entry = (GenObj_sg2_c2_0005d8e8_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((void *) value)) + ((u32)(__INTPTR_TYPE__) cursor));
    cursor = cursor + 1;
    *handle = 0xffff;
    handle = (u16 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + 2);
    entry->f_3e8c = 0;
  }
  while (cursor != ((void *) 4));
  value->f_3e78 = 0;
  value->f_3fd4 = 0;
  value->f_3fdb = 0;
  return;
}
