/* GT PSP EBOOT 0x00256b64 - leaf helper */
#include "r4u_st.h"

void fn_str_strecord_00256b64(R4uObj_00256b64_value *value, R4uObj_00256b64_value2 *value2, R4uObj_00256b64_object3 *object3)
{
  R4uFrame_00256b64 frame;
  R4uObj_00256b64_ptr *entry;
  s32 offset;
  R4uObj_00256b64_tmp2 *entry2;
  u32 offset2;
  u32 offset3;
  entry = GT_LOAD_P(R4uObj_00256b64_ptr, object3->f_0);
  if (entry == 0)
  {
    if (value->f_3c != 0)
    {
      offset3 = 0;
      entry = GT_LOAD_P(R4uObj_00256b64_ptr, value->f_38);
      while (1)
      {
        if (entry == 0)
        {
          r4u_callee_00257b7c(r4u_str_004abb04);
        }
        offset = GT_LOAD_FN(R4uVfn_00256b64_1, GT_LOAD_P(R4uVt_00256b64_ptr, entry->f_0)->f_120)(entry, 0, 0);
        offset = offset3 * offset;
        entry2 = GT_LOAD_P(R4uObj_00256b64_tmp2, value2->f_1c);
        offset3 = offset3 + 1;
        if (entry2 == 0)
        {
          entry2 = GT_LOAD_P(R4uObj_00256b64_tmp2, value2->f_18);
          if (entry2 == 0)
          {
            r4u_callee_00257b7c(r4u_str_004abb0c);
          }
          entry2 = GT_LOAD_P(R4uObj_00256b64_tmp2, entry2->f_c);
        }
        r4u_callee_00253b54(frame.f_3c, &value->f_38, &value2->f_18, ((void *) entry2) + offset);
        offset = frame.f_3c[0];
        if (frame.f_3c[0] == 0)
        {
          r4u_callee_00257b7c(r4u_str_004abbb4);
        }
        r4u_callee3_00252824(offset, object3);
        r4u_callee2_002579ec(frame.f_3c);
        if (value->f_3c_u32 <= offset3)
          break;
        entry = GT_LOAD_P(R4uObj_00256b64_ptr, value->f_38);
      }

    }
  }
  else
  {
    offset = GT_LOAD_FN(R4uVfn_00256b64_1, GT_LOAD_P(R4uVt_00256b64_ptr, entry->f_0)->f_78)(entry, value2, object3);
    if (offset != 0)
    {
      entry = GT_LOAD_P(R4uObj_00256b64_ptr, object3->f_0);
      if (entry == 0)
      {
        r4u_callee_00257b7c(r4u_str_004abb14);
        offset = 0;
      }
      else
      {
        (void) offset;
      }
      offset3 = GT_LOAD_FN(R4uVfn_00256b64_2, GT_LOAD_P(R4uVt_00256b64_ptr, entry->f_0)->f_7c)(entry);
      if (value->f_3c_u32 < offset3)
      {
        offset3 = value->f_3c_u32;
      }
      if (offset3 != 0)
      {
        offset2 = 0;
        entry = GT_LOAD_P(R4uObj_00256b64_ptr, object3->f_0);
        while (1)
        {
          if (entry == 0)
          {
            r4u_callee_00257b7c(r4u_str_004abb14);
          }
          GT_LOAD_FN(R4uVfn_00256b64_3, GT_LOAD_P(R4uVt_00256b64_ptr, entry->f_0)->f_84)(frame.f_40, entry, offset2);
          r4u_callee3_0025270c(value2, offset2, frame.f_40);
          offset2 = offset2 + 1;
          r4u_callee_002579ec(frame.f_40);
          if (offset3 == offset2)
            break;
          entry = GT_LOAD_P(R4uObj_00256b64_ptr, object3->f_0);
        }

      }
    }
  }
  return;
}
