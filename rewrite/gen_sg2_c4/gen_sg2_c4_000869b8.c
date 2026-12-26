/* GT PSP EBOOT 0x000869b8 - leaf helper */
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

void gen_sg2_c4_000869b8(GenObj_sg2_c4_arg0_3a5d15 *value, s32 value2, void *value3, u32 value4, u32 value5, u32 value6, u32 value7_word)
{
  u8 value7 = (u8) value7_word;
  GenObj_sg2_c4_000869b8_tmp *entry;
  GenObj_sg2_c4_000869b8_ptr *entry2;
  u32 word;
  s32 offset;
  void *handle;
  (void) value4;
  entry = ((void *) value) + (value2 * 0xa8);
  handle = ((void *) entry) + 0xd78;
  gen_callee_abf88b_00378830(handle, value3, 0x10);
  entry->f_d90 = value5;
  word = 0xffffffff;
  entry->f_d94 = value6;
  entry->f_d8c = 0xffff;
  entry->f_d89 = 0;
  entry->f_d8a = 0;
  entry->f_d8b = 0;
  if (value->f_1c35 == '\0')
  {
    word = 0x481907ff;
  }
  entry->f_d9c = 0;
  offset = 0;
  entry->f_d98 = word;
  entry = handle;
  do
  {
    word = 0xffffffff;
    if (value->f_1c35 == '\0')
    {
      word = 0x481907ff;
    }
    offset = offset + 1;
    entry->f_28 = word;
    entry->f_68 = 0;
    entry = ((void *) entry) + 4;
  }
  while (offset != 0x10);
  if (value7 != '\0')
  {
    gen_callee_a9673a_00086878((u8 *) (((u8 *) (((void *) value) + (value2 * 0xa8))) + 0x1018), handle);
    gen_callee_a9673a_00086878(((void *) value) + (0x12b8 + (value2 * 0xa8)), handle);
    entry2 = (GenObj_sg2_c4_000869b8_ptr *) (((u8 *) (((void *) value) + 0x1560)) + (value2 * 0x1b0));
    entry2->f_0 = 0;
    entry = 0;
    entry2->f_2 = 0;
    entry2->f_4 = 0;
    do
    {
      word = 0xffffffff;
      if (value->f_1c35 == '\0')
      {
        word = 0x481907ff;
      }
      entry = (GenObj_sg2_c4_000869b8_tmp *) (((u8 *) entry) + 1);
      entry2->f_1c = word;
      entry2 = (GenObj_sg2_c4_000869b8_ptr *) (((u8 *) entry2) + 4);
    }
    while (entry != ((void *) 100));
  }
  return;
}
