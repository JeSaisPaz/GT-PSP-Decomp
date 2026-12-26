/* GT PSP EBOOT 0x00001d9c - leaf helper */
#include "gen_sg2_chunk1.h"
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

void gen_sg2_chunk1_00001d9c(void *value)
{
  GenObj_sg2_chunk1_00001d9c_ptr2 *entry;
  GenObj_sg2_chunk1_00001d9c_ptr2 *entry2;
  s32 offset;
  GenObj_sg2_chunk1_00001d9c_ptr3 *entry3;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  gen_callee_e5cf48_00332018(value, 0, 0x10488);
  entry3 = (void *) (((u8 *) value) + 0x10050);
  offset4 = 0;
  offset3 = 0;
  offset2 = 0;
  do
  {
    entry = (void *) (((u8 *) ((void *) (((u8 *) value) + offset3))) + 0x5550);
    offset = 0;
    entry2 = (void *) (((u8 *) value) + offset2);
    do
    {
      offset = offset + 1;
      entry2->f_0 = 0xffffffff;
      entry2->f_4 = 0xffffffff;
      entry2->f_10 = 0;
      entry2->f_14 = 0;
      entry2->f_8 = 0x481907ff;
      entry2->f_c = 0xff;
      entry2->f_d = 0xff;
      entry2->f_e = 0xff;
      entry2->f_f = 0xff;
      entry2 = ((void *) entry2) + 0x18;
      ((u32 *) entry)[-0x38] = 0;
      ((u32 *) entry)[-0x37] = 0;
      entry->f_10 = 0;
      entry->f_14 = 0;
      ((u32 *) entry)[-0x3c] = 0xffffffff;
      ((u32 *) entry)[-0x3b] = 0xffffffff;
      ((u32 *) entry)[-0x3a] = 0xffffffff;
      *((u8 *) (((void *) entry) + (-228))) = 0xff;
      *((u8 *) (((u8 *) entry) + (-0xe3))) = 0xff;
      *((u8 *) (((u8 *) entry) + (-0xe2))) = 0xff;
      *((u8 *) (((u8 *) entry) + (-0xe1))) = 0xff;
      entry->f_0 = 0xffffffff;
      entry->f_4 = 0xffffffff;
      entry->f_8 = 0xffffffff;
      entry->f_c = 0xff;
      entry->f_d = 0xff;
      entry->f_e = 0xff;
      entry->f_f = 0xff;
      entry = ((void *) entry) + 0x18;
    }
    while (offset != 10);
    offset4 = offset4 + 1;
    entry3->f_0 = 4;
    offset2 = offset2 + 0xf0;
    offset3 = offset3 + 0x1e0;
    entry3->f_4 = 0;
    entry3->f_8 = 0;
    entry3 = ((void *) entry3) + 0xc;
  }
  while (offset4 != 0x5a);
  entry3 = (void *) (((u8 *) value) + 0xfd20);
  offset2 = 0;
  do
  {
    offset2 = offset2 + 1;
    entry3->f_0 = 0xffffffff;
    entry3->f_4 = 0x481907ff;
    entry3 = (void *) (&entry3->f_8);
  }
  while (offset2 != 0x66);
  return;
}
