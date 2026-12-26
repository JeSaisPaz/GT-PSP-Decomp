/* GT PSP EBOOT 0x0009c404 - leaf helper */
#include "gen_sg2_b5.h"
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

void gen_sg2_b5_0009c404(GenObj_sg2_b5_arg0_e52920 *value, u32 *object2)
{
  u8 *cursor;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_sg2_b5_0009c404_ptr *entry;
  u32 *handle;
  GenObj_sg2_b5_0009c404_ptr3 *entry2;
  cursor = (void *) GT_LOAD_P(void, value->f_c_ptr);
  handle = (void *) (cursor + 0xa78);
  do
  {
    entry2 = (void *) object2;
    entry = (void *) handle;
    word = entry->f_4;
    word2 = entry->f_8;
    word3 = entry->f_c;
    entry2->f_0 = entry->f_0;
    handle = ((void *) entry) + 0x10;
    entry2->f_4 = word;
    entry2->f_8 = word2;
    entry2->f_c = word3;
    object2 = &entry2->f_10;
  }
  while (handle != ((void *) (cursor + 0xaa8)));
  word = *handle;
  word2 = entry->f_14;
  entry2->f_18 = entry->f_18;
  entry2->f_10 = word;
  entry2->f_14 = word2;
  return;
}
