/* GT PSP EBOOT 0x002572d0 - leaf helper */
#include "r4u_st.h"

void fn_str_strecord_002572d0(R4uObj_002572d0_value *value, R4uObj_002572d0_value2 *value2)
{
  R4uFrame_002572d0 frame;
  s32 offset;
  R4uObj_002572d0_tmp2 *entry;
  R4uObj_002572d0_ptr *entry2;
  u32 offset2;
  if (value->f_3c != 0)
  {
    offset2 = 0;
    entry2 = GT_LOAD_P(R4uObj_002572d0_ptr, value->f_38);
    while (1)
    {
      if (entry2 == 0)
      {
        r4u_callee_00257b7c(r4u_str_004abb04);
      }
      offset = GT_LOAD_FN(R4uVfn_002572d0_1, GT_LOAD_P(R4uVt_002572d0_ptr, entry2->f_0)->f_120)(entry2);
      offset = offset2 * offset;
      entry = GT_LOAD_P(R4uObj_002572d0_tmp2, value2->f_1c);
      offset2 = offset2 + 1;
      if (entry == 0)
      {
        entry = GT_LOAD_P(R4uObj_002572d0_tmp2, value2->f_18);
        if (entry == 0)
        {
          r4u_callee_00257b7c(r4u_str_004abb0c);
        }
        entry = GT_LOAD_P(R4uObj_002572d0_tmp2, entry->f_c);
      }
      r4u_callee_00253b54(frame.f_40, &value->f_38, &value2->f_18, ((void *) entry) + offset);
      offset = frame.f_40[0];
      if (frame.f_40[0] == 0)
      {
        r4u_callee_00257b7c(r4u_str_004abbb4);
      }
      r4u_callee2_00252974(offset);
      r4u_callee2_002579ec(frame.f_40);
      if (value->f_3c_u32 <= offset2)
        break;
      entry2 = GT_LOAD_P(R4uObj_002572d0_ptr, value->f_38);
    }

  }
  return;
}
