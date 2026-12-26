/* GT PSP EBOOT 0x00086b4c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00086b4c(GenObj_front_08_arg0_c55b5b *value, u32 value2_word, u32 value3, u32 value4)
{
  u8 value2 = (u8) value2_word;
  GenObj_front_08_00086b4c_tmp *entry;
  GenObj_front_08_00086b4c_tmp2 *entry2;
  void *handle;
  (void) value3;
  handle = 0;
  entry = (void *) value;
  entry2 = (void *) value;
  do
  {
    entry2->f_11 = 0;
    entry2 = ((void *) entry2) + 0xa8;
    GT_STORE_P(entry->f_d20_ptr1 , handle);
    handle = ((void *) handle) + 1;
    entry = ((void *) entry) + 4;
  }
  while (handle != ((void *) 0x14));
  value->f_d70 = 0;
  entry = (void *) value;
  entry2 = 0;
  do
  {
    handle = ((void *) entry2) + 1;
    gen_callee_bf123e_000869b8(value, entry2, gen_arru8_00485a84, value4, 0, 0, 1);
    entry->f_1c2a = 0;
    entry->f_1558 = 0xffff;
    entry->f_1c20 = 0;
    entry = ((void *) entry) + 2;
    entry2 = handle;
  }
  while (handle != ((void *) 4));
  value->f_1c35 = value2;
  value->f_1c28 = 0;
  value->f_1c32 = 0;
  value->f_1c34 = 0;
  return;
}
