/* GT PSP EBOOT 0x00014168 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00014168(GenObj_front_arg0_c6d155 *value, GenObj_front_arg1_b293d0 *object2)
{
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_front_arg1_b293d0 *entry;
  u32 *handle;
  u32 *handle2;
  void *cursor;
  cursor = ((void *) value) + 4;
  if (value->f_10 == 100)
  {
    gen_callee_00385dac(cursor, 1);
  }
  handle2 = ((void *) object2) + 0x90;
  entry = (cursor + (value->f_8 * 0x94)) + 0x10;
  do
  {
    word = object2->f_4;
    word2 = object2->f_8;
    word3 = object2->f_c;
    entry->f_0 = object2->f_0;
    object2 = ((void *) object2) + 0x10;
    handle = ((void *) entry) + 0x10;
    entry->f_4 = word;
    entry->f_8 = word2;
    entry->f_c = word3;
    entry = (void *) handle;
  }
  while (((void *) object2) != handle2);
  *handle = object2->f_0;
  gen_callee_00385dd4(cursor, 1);
  return;
}
