/* GT PSP EBOOT 0x0007e9a0 - leaf helper */
#include "gen_sg2_c3.h"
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

void gen_sg2_c3_0007e9a0(GenVtObj_sg2_c3_004be6b4 *value)
{
  u8 word;
  GenVtObj_sg2_c3_004be6b4 *entry;
  GenVtObj_sg2_c3_004be6b4 *entry2;
  GenVtObj_sg2_c3_004be6b4 *entry3;
  s32 offset;
  offset = 0;
  entry2 = (void *) value;
  do
  {
    entry = (void *) GT_LOAD_P(void, entry2->f_40_ptr);
    offset = offset + 1;
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_0007e9a0_1, GT_LOAD_P(GenVt_0007e9a0_ptr, entry->f_0)->f_2c)(entry);
      entry2->f_40 = 0;
    }
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 3);
  GT_STORE_P(value->f_54 , gen_tbl_004be590);
  GT_STORE_P(value->f_58 , gen_tbl_004be6b4);
  if (((value != (void *)(__INTPTR_TYPE__)(-0xdc))) && ((((void *) value) + 0x12c) != (((void *) value) + 0xdc)))
  {
    entry3 = ((void *) value) + 0x118;
    do
    {
      GT_LOAD_FN(GenVfn_0007e9a0_1, GT_LOAD_P(GenVt_0007e9a0_ptr2, entry3->f_0_ptr1)->f_0)(entry3);
      word = entry3 != (((void *) value) + 0xdc);
      entry3 = ((void *) entry3) + (-20);
    }
    while (word);
  }
  if (((value != (void *)(__INTPTR_TYPE__)(-0x6c))) && (((GenVtObj_sg2_c3_004be6b4 *) (((u8 *) value) + 0x6c)) != ((GenVtObj_sg2_c3_004be6b4 *) (((u8 *) value) + 0xdc))))
  {
    entry3 = (void *) ((GenVtObj_sg2_c3_004be6b4 *) (((u8 *) value) + 0xc0));
    do
    {
      GT_LOAD_FN(GenVfn_0007e9a0_1, GT_LOAD_P(GenVt_0007e9a0_ptr2, entry3->f_0_ptr1)->f_0)(entry3);
      word = ((void *) entry3) != ((void *) ((GenVtObj_sg2_c3_004be6b4 *) (((u8 *) value) + 0x6c)));
      entry3 = (GenVtObj_sg2_c3_004be6b4 *) (((u8 *) entry3) + (-28));
    }
    while (word);
  }
  GT_STORE_P(value->f_54 , gen_tbl_004bb428);
  GT_STORE_P(value->f_58 , gen_tbl_004bd6a0);
  entry = GT_LOAD_P(GenVtObj_sg2_c3_004be6b4, value->f_50);
  if ((entry != 0) && ((entry2 = GT_LOAD_P(GenVtObj_sg2_c3_004be6b4, entry->f_4), GT_STORE_P(entry->f_4_ptr1 , (GenVtObj_sg2_c3_004be6b4 *) (((u8 *) entry2) + (-1))), entry2 == ((void *) 1))))
  {
    GT_LOAD_FN(GenVfn_0007e9a0_1, GT_LOAD_P(GenVt_0007e9a0_ptr, entry->f_0)->f_8)(entry);
    entry2 = GT_LOAD_P(GenVtObj_sg2_c3_004be6b4, entry->f_8);
    GT_STORE_P(entry->f_8_ptr1 , (GenVtObj_sg2_c3_004be6b4 *) (((u8 *) entry2) + (-1)));
    if (entry2 == ((void *) 1))
    {
      GT_LOAD_FN(GenVfn_0007e9a0_1, GT_LOAD_P(GenVt_0007e9a0_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }
  return;
}
