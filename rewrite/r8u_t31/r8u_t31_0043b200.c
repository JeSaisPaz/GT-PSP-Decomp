/* GT PSP EBOOT 0x0043b200 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0043b200(u32 value, GenObj_t31_arg1_ee8d16 *value2)
{
  GenObj_t31_0043b200_ptr *entry;
  GenObj_t31_0043b200_tmp *entry2;
  void *node;
  GenObj_t31_0043b200_tmp2 *entry3;
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  entry2 = R8U_P(R8U_A((void *) value2) + 0x298);
  if (R8U_A(value2) != (-0x18))
  {
    while (entry3 = R8U_P(R8U_A((void *) entry2) + (-20)), R8U_A(entry2) != (R8U_A((void *) value2) + 0x18))
    {
      entry = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P(R8U_A((void *) entry2) + (-16))))));
      entry2 = (void *) entry3;
      if ((entry != 0) && ((entry3 = GT_LOAD_P(GenObj_t31_0043b200_tmp2, entry->f_4), GT_STORE_P(entry->f_4 , R8U_P(R8U_A((void *) entry3) + (-1))), R8U_A(entry3) == 1)))
      {
        GT_LOAD_FN(GenVfn_0043b200_1, GT_LOAD_P(GenVt_0043b200_ptr, entry->f_0)->f_8)(entry);
        entry3 = GT_LOAD_P(GenObj_t31_0043b200_tmp2, entry->f_8);
        GT_STORE_P(entry->f_8 , R8U_P(R8U_A((void *) entry3) + (-1)));
        if (R8U_A(entry3) == 1)
        {
          GT_LOAD_FN(GenVfn_0043b200_1, GT_LOAD_P(GenVt_0043b200_ptr, entry->f_0)->f_c)(entry);
        }
      }
    }

  }
  entry2 = GT_LOAD_P(GenObj_t31_0043b200_tmp, value2->f_4);
  value2->f_14 = 0;
  value2->f_10 = value2->f_8;
  GT_STORE_P(value2->f_c , entry2);
  if (entry2 != 0)
  {
    entry3 = GT_LOAD_P(GenObj_t31_0043b200_tmp2, entry2->f_80);
    if (entry3 != 0)
    {
      do
      {
        node = entry3;
        entry3 = GT_LOAD_P(GenObj_t31_0043b200_tmp2, entry3->f_80);
        gen_callee_00331254((s32) gt_u32_from_ptr(node));
      }
      while (entry3 != 0);
      entry2 = GT_LOAD_P(GenObj_t31_0043b200_tmp, value2->f_4);
    }
    while (entry2 != 0)
    {
      node = entry2;
      entry2 = GT_LOAD_P(GenObj_t31_0043b200_tmp, entry2->f_84);
      gen_callee_00331254((s32) gt_u32_from_ptr(node));
    }

  }
  gen_callee2_00360654(value2);
  return;
}
