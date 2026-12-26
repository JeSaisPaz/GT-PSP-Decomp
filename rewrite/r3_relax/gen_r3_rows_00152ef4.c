/* GT PSP EBOOT 0x00152ef4 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00152ef4(GenObj_r3_rows_arg0_b0bf63 *object)
{
  GenObj_r3_rows_00152ef4_tmp *entry;
  u32 result;
  void *wheel;
  GenObj_r3_rows_00152ef4_ptr *entry2;
  GenObj_r3_rows_00152ef4_tmp3 *entry3;
  entry3 = GT_LOAD_P(GenObj_r3_rows_00152ef4_tmp3, object->f_0);
  entry = gen_callee_00148cb8();
  if ((entry == 0) || ((entry = gen_callee2_001517bc(object), entry == 0)))
  {
    entry = 0;
    do
    {
      wheel = gen_callee2_00138780(object, entry);
      entry2 = GT_LOAD_P(GenObj_r3_rows_00152ef4_ptr, entry3->f_14);
      entry = ((void *) entry) + 1;
      if (entry2 != 0)
      {
        GT_LOAD_FN(GenVfn_00152ef4_1, GT_LOAD_P(GenVt_00152ef4_ptr, entry2->f_0)->f_8)(entry2, wheel);
      }
    }
    while (entry != ((void *) 4));
    entry = 0;
    result = 0x3f800000;
    do
    {
      entry3 = gen_callee2_00138780(object, entry);
      entry = ((void *) entry) + 1;
      if (entry3->f_1c < 0.5f)
      {
        entry3->f_20 = 0;
        entry3->f_18 = 0;
        entry3->f_1c_u32 = result;
      }
    }
    while (entry != ((void *) 4));
  }
  else
  {
    entry = gen_callee_00138780(object, 0);
    entry2 = GT_LOAD_P(GenObj_r3_rows_00152ef4_ptr, entry3->f_14);
    if (entry2 != 0)
    {
      GT_LOAD_FN(GenVfn_00152ef4_1, GT_LOAD_P(GenVt_00152ef4_ptr, entry2->f_0)->f_8)(entry2, entry);
    }
    if (entry->f_1c < 0.5f)
    {
      entry->f_1c_u32 = 0x3f800000;
      entry->f_20 = 0;
      entry->f_18 = 0;
    }
  }
  return;
}
