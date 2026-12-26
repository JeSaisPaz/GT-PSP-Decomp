/* GT PSP EBOOT 0x0009d004 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009d004(GenObj_front_08_arg0_c1768d *value)
{
  GenObj_front_08_0009d004_ptr *entry;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_front_08_0009d004_ptr *entry2;
  u32 *handle;
  u32 *handle2;
  if (value->f_c != 0)
  {
    value->f_8 = value->f_c;
    value->f_c_u32 = 0;
  }
  entry = (void *) GT_LOAD_P(void, value->f_8_ptr);
  if (entry != 0)
  {
    handle2 = ((void *) entry) + 0x30;
    entry2 = (void *) (((void *) value) + 0x10);
    do
    {
      word = entry->f_4;
      word2 = entry->f_8;
      word3 = entry->f_c;
      entry2->f_0 = entry->f_0;
      entry = ((void *) entry) + 0x10;
      handle = ((void *) entry2) + 0x10;
      entry2->f_4 = word;
      entry2->f_8 = word2;
      entry2->f_c = word3;
      entry2 = (void *) handle;
    }
    while (((void *) entry) != handle2);
    *handle = entry->f_0;
    if (value->f_78 != '\0')
    {
      value->f_78_u8 = 0;
      entry2 = (void *) (((void *) value) + 0x44);
      entry = (void *) GT_LOAD_P(void, value->f_8_ptr);
      do
      {
        word = entry2->f_4;
        word2 = entry2->f_8;
        word3 = entry2->f_c;
        entry->f_0 = entry2->f_0;
        entry2 = ((void *) entry2) + 16;
        handle2 = ((void *) entry) + 16;
        entry->f_4 = word;
        entry->f_8 = word2;
        entry->f_c = word3;
        entry = (void *) handle2;
      }
      while (((void *) entry2) != ((void *) (((void *) value) + 0x74)));
      *handle2 = entry2->f_0;
    }
  }
  return;
}
