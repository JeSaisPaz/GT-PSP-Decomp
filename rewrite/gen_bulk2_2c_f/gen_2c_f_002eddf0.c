/* GT PSP EBOOT 0x002eddf0 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002eddf0(GenObj_2c_f_arg0_41bdfc *value)
{
  GenObj_2c_f_002eddf0_tmp *entry;
  GenObj_2c_f_002eddf0_tmp *node;
  GenObj_2c_f_002eddf0_tmp2 *entry2;
  GenObj_2c_f_002eddf0_ptr *entry3;
  entry3 = (void *) (&value->f_4);
  gen_callee_002ed490(value);
  entry = GT_LOAD_P(GenObj_2c_f_002eddf0_tmp, value->f_4);
  entry2 = (void *) GT_LOAD_P(void, entry->f_4_ptr);
  entry->f_14 = 0;
  entry->f_8 = 0;
  entry->f_4 = 0;
  entry->f_10 = 0;
  entry->f_c = 0;
  if (entry2 != 0)
  {
    entry = GT_LOAD_P(GenObj_2c_f_002eddf0_tmp, entry2->f_80);
    if (entry != 0)
    {
      do
      {
        node = entry;
        entry = GT_LOAD_P(GenObj_2c_f_002eddf0_tmp, entry->f_80);
        gen_callee_00331254((s32) ((__INTPTR_TYPE__) node));
        if (entry == 0)
          goto label_1;
      }
      while (1);
    }
    entry = GT_LOAD_P(GenObj_2c_f_002eddf0_tmp, entry2->f_84);
    while (gen_callee2_00331254(entry2), entry2 = (void *) entry, entry != 0)
    {
      label_1:
      entry = GT_LOAD_P(GenObj_2c_f_002eddf0_tmp, entry2->f_84);

    }

  }
  GT_LOAD_P(GenObj_2c_f_GenObjNest_002eddf0_1, entry3->f_0)->f_2b0 = 0;
  GT_LOAD_P(GenObj_2c_f_GenObjNest_002eddf0_1, entry3->f_0)->f_2b4 = 0;
  GT_LOAD_P(GenObj_2c_f_GenObjNest_002eddf0_1, entry3->f_0)->f_2b8 = 0;
  GT_LOAD_P(GenObj_2c_f_GenObjNest_002eddf0_1, entry3->f_0)->f_2bc = 0;
  return;
}
