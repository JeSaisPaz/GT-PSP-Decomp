/* GT PSP EBOOT 0x0039acb4 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

GenObj_38_b_nt_0039acb4_ptr *gen_38_b_nt_0039acb4(u8 *value)
{
  GenObj_38_b_nt_0039acb4_ptr *entry;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_38_b_nt_0039acb4_ptr4 *entry2;
  u32 *handle;
  GenObj_38_b_nt_0039acb4_ptr4 *entry3;
  entry = gen_callee_0035e344(0x78);
  GT_STORE_P(entry->f_0 , gen_tbl_004bc7f8);
  entry3 = (void *) (value + 4);
  entry2 = ((void *) entry) + 4;
  do
  {
    word = entry3->f_4;
    word2 = entry3->f_8;
    word3 = entry3->f_c;
    entry2->f_0 = entry3->f_0;
    entry3 = ((void *) entry3) + 0x10;
    handle = ((void *) entry2) + 0x10;
    entry2->f_4 = word;
    entry2->f_8 = word2;
    entry2->f_c = word3;
    entry2 = (void *) handle;
  }
  while (((void *) entry3) != ((void *) (value + 0x74)));
  *handle = entry3->f_0;
  return entry;
}
