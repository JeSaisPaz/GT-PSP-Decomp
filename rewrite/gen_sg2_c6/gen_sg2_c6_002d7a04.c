/* GT PSP EBOOT 0x002d7a04 - leaf helper */
#include "gen_sg2_c6.h"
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

void gen_sg2_c6_002d7a04(u32 value)
{
  GenObj_sg2_c6_002d7a04_ptr *entry;
  GenObj_sg2_c6_002d7a04_ptr2 *entry2;
  GenObj_sg2_c6_002d7a04_ptr3 *entry3;
  GenObj_sg2_c6_002d7a04_tmp *entry4;
  entry = gen_callee_6260df_002d7278(value, gen_str_0048cdec);
  if (entry != 0)
  {
    entry->f_10 = 1;
    gen_callee_0e9247_002db910(value, 0);
    gen_callee_a1d1f1_002d827c(value, 1);
    gen_callee_c4e876_002e7808();
    entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr2);
    entry->f_c = 0;
    if (((void *) entry3) != entry)
    {
      GT_STORE_P(entry3->f_4_ptr1 , GT_LOAD_P(GenObj_sg2_c6_002d7a04_ptr2, entry->f_4));
      entry2 = GT_LOAD_P(GenObj_sg2_c6_002d7a04_ptr2, entry->f_4);
      GT_STORE_P(entry->f_4 , (GenObj_sg2_c6_002d7a04_ptr2 *)(__INTPTR_TYPE__) ((s32)(__INTPTR_TYPE__) entry));
      GT_STORE_P(entry2->f_0_ptr2 , entry3);
      entry->f_0_s32 = (s32)(__INTPTR_TYPE__) entry;
    }
    entry4 = GT_LOAD_P(void, gen_ptr_0053c644);
    GT_STORE_P(entry->f_4 , (GenObj_sg2_c6_002d7a04_ptr2 *) ((s32)(__INTPTR_TYPE__) gen_arru8_0053c644));
    GT_STORE_P(entry4->f_4_ptr1 , entry);
    GT_STORE_P(entry->f_0_ptr3 , (void *) entry4);
    GT_STORE_P(GT_LOAD_P(GenObj_sg2_c6_002d7a04_ptr2, entry->f_4)->f_0 , entry);
    entry4 = GT_LOAD_P(GenObj_sg2_c6_002d7a04_tmp, entry->f_70);
    gen_callee_b5e795_002d9674(entry);
    gen_callee_a1d391_002e782c();
    if (entry4 != 0)
    {
      gen_callee_4bc9ba_002de088(1);
    }
  }
  return;
}
