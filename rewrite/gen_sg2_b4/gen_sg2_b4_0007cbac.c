/* GT PSP EBOOT 0x0007cbac - leaf helper */
#include "gen_sg2_b4.h"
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

void gen_sg2_b4_0007cbac(GenObj_sg2_b4_arg0_334474 *value)
{
  GenObj_sg2_b4_0007cbac_ptr *entry;
  s32 offset;
  if (GT_LOAD_P(void, value->f_4_ptr) == 0)
  {
    entry = (void *) GT_LOAD_P(void, value->f_8_ptr);
  }
  else
  {
    GT_LOAD_FN(GenVfn_0007cbac_1, GT_LOAD_P(GenVt_0007cbac_obj1, ((GenObj_sg2_b4_0007cbac_obj1 *) GT_LOAD_P(void, value->f_4_ptr))->f_0)->f_2c)(((GenObj_sg2_b4_0007cbac_obj1 *) GT_LOAD_P(void, value->f_4_ptr)));
    value->f_4 = 0;
    entry = (void *) GT_LOAD_P(void, value->f_8_ptr);
  }
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0007cbac_1, GT_LOAD_P(GenVt_0007cbac_ptr, entry->f_0)->f_2c)(entry);
    value->f_8 = 0;
  }
  gen_callee_487d13_0007c874(value);
  entry = GT_LOAD_P(GenObj_sg2_b4_0007cbac_ptr, value->f_34);
  if (entry == 0)
  {
    label_1:
    entry = GT_LOAD_P(GenObj_sg2_b4_0007cbac_ptr, value->f_18);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0007cbac_2, GT_LOAD_P(GenVt_0007cbac_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_0007cbac_2, GT_LOAD_P(GenVt_0007cbac_ptr, entry->f_0)->f_c)(entry);
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_sg2_b4_0007cbac_ptr, value->f_18);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_sg2_b4_0007cbac_ptr, value->f_18);
    }
  }
  GT_STORE_P(value->f_20 , gen_tbl_004bb368);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_sg2_b4_0007cbac_ptr, value->f_10);
      goto label_2;
    }
    GT_LOAD_FN(GenVfn_0007cbac_2, GT_LOAD_P(GenVt_0007cbac_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_sg2_b4_0007cbac_ptr, value->f_10);
      goto label_2;
    }
    GT_LOAD_FN(GenVfn_0007cbac_2, GT_LOAD_P(GenVt_0007cbac_ptr, entry->f_0)->f_c)(entry);
  }
  entry = GT_LOAD_P(GenObj_sg2_b4_0007cbac_ptr, value->f_10);
  label_2:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0007cbac_2, GT_LOAD_P(GenVt_0007cbac_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0007cbac_2, GT_LOAD_P(GenVt_0007cbac_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }

  return;
}
