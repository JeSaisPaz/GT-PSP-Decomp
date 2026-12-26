/* GT PSP EBOOT 0x003a237c - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_003a237c(GenObj_38_b_nt_arg0_89397b *value, u32 value2)
{
  u32 result;
  GenObj_38_b_nt_003a237c_ptr *entry;
  GenObj_38_b_nt_003a237c_tmp2 *entry2;
  u32 offset;
  u32 state;
  gen_callee_003529a0();
  gen_callee_003526bc(value->f_8);
  entry2 = (void *) GT_LOAD_P(void, value->f_8_ptr);
  if (entry2->f_9a < 1)
  {
    entry = GT_LOAD_P(GenObj_38_b_nt_003a237c_ptr, entry2->f_48);
  }
  else
  {
    entry2 = gen_callee_003503b4((s32) entry2->f_9a, ((void *) entry2) + 0x9c);
    if (entry2 == 0)
      goto label_1;
    entry2 = (void *) GT_LOAD_P(void, value->f_8_ptr);
    entry = GT_LOAD_P(GenObj_38_b_nt_003a237c_ptr, entry2->f_48);
  }
  if (entry == 0)
  {
    state = 0;
    if (GT_LOAD_P(GenObj_38_b_nt_GenObjNest_003a237c_1, entry2->f_40) != 0)
    {
      state = (u32) GT_LOAD_P(GenObj_38_b_nt_GenObjNest_003a237c_1, entry2->f_40)->f_10;
    }
  }
  else
  {
    state = GT_LOAD_FN(GenVfn_003a237c_1, GT_LOAD_P(GenVt_003a237c_ptr, entry->f_0)->f_48)(entry);
  }
  result = gen_callee_00080b1c(value2);
  value->f_18 = result;
  if (state != 0)
  {
    offset = 0;
    result = value->f_8;
    while (1)
    {
      entry2 = gen_callee_00080d6c(result, offset);
      if (entry2 != 0)
      {
        gen_callee_00080bd8(value->f_c, offset);
        gen_callee_002f6170(value->f_10, offset, value->f_14, value->f_18);
      }
      offset = offset + 1;
      if (state == offset)
        break;
      result = value->f_8;
    }

  }
  label_1:
  gen_callee_00352940();

  return;
}
