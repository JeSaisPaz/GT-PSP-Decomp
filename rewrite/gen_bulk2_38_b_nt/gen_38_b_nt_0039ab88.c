/* GT PSP EBOOT 0x0039ab88 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

GenObj_38_b_nt_0039ab88_ptr2 *gen_38_b_nt_0039ab88(u8 *value)
{
  u32 *handle;
  GenObj_38_b_nt_0039ab88_ptr2 *entry;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_38_b_nt_0039ab88_ptr3 *entry2;
  GenObj_38_b_nt_0039ab88_ptr4 *entry3;
  u32 *handle2;
  entry = gen_callee_0035e344(0x3f0);
  GT_STORE_P(entry->f_0 , gen_tbl_004bc200);
  handle = ((void *) entry) + 4;
  handle2 = (void *) (value + 4);
  do
  {
    entry3 = (void *) handle2;
    entry2 = (void *) handle;
    word = entry3->f_4;
    word2 = entry3->f_8;
    word3 = entry3->f_c;
    entry2->f_0 = entry3->f_0;
    handle2 = ((void *) entry3) + 0x10;
    entry2->f_4 = word;
    entry2->f_8 = word2;
    entry2->f_c = word3;
    handle = &entry2->f_10;
  }
  while (handle2 != ((void *) (value + 0x3e4)));
  word = *handle2;
  word2 = entry3->f_14;
  entry2->f_18 = entry3->f_18;
  entry2->f_10 = word;
  entry2->f_14 = word2;
  return entry;
}
