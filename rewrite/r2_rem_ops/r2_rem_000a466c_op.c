/* GT PSP EBOOT 0x000a466c - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000a466c_op(GenObj_rem_arg0_bd4cc2 *value, u32 *object2)
{
  u8 *cursor;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_rem_000a466c_ptr *entry;
  GenObj_rem_000a466c_ptr *handle;
  GenObj_rem_000a466c_ptr3 *entry2;
  cursor = GT_LOAD_P(u8, value->f_8);
  handle = (void *) (cursor + 0x54);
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
  while (handle != ((void *) (cursor + 0x94)));
  word = handle->f_0;
  entry2->f_14 = entry->f_14;
  entry2->f_10 = word;
  return;
}
