/* GT PSP EBOOT 0x00397064 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_00397064(u32 value, u32 *object2, u32 *object3)
{
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_38_b_nt_00397064_ptr *entry;
  u32 *handle;
  GenObj_38_b_nt_00397064_ptr3 *entry2;
  (void) value;
  handle = object3;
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
  while (handle != (((void *) object3) + 1008));
  word = *handle;
  word2 = entry->f_14;
  entry2->f_18 = entry->f_18;
  entry2->f_10 = word;
  entry2->f_14 = word2;
  return;
}
