/* GT PSP EBOOT 0x002a57d4 - leaf helper */
#include "r5u_core.h"

void r5u_core_002a57d4(R5uObj_002a57d4_value *value)
{
  R5uFrame_002a57d4 frame;
  R5uObj_002a57d4_tmp *entry;
  R5uObj_002a57d4_ptr *entry2;
  void *handle;
  handle = ((void *) value) + 0xc;
  entry = GT_LOAD_P(R5uObj_002a57d4_tmp, value->f_14);
  if (entry != handle)
  {
    entry2 = GT_LOAD_P(R5uObj_002a57d4_ptr, entry->f_14);
    while (1)
    {
      if (entry2 != 0)
      {
        GT_LOAD_FN(R5uVfn_002a57d4_1, GT_LOAD_P(R5uVt_002a57d4_ptr, entry2->f_0)->f_4)(entry2);
      }
      entry = r5u_callee_0035b100(entry);
      if (handle == entry)
        break;
      entry2 = GT_LOAD_P(R5uObj_002a57d4_ptr, entry->f_14);
    }

  }
  r5u_callee_0042e95c(((void *) value) + 8, value->f_10);
  GT_STORE_P(value->f_18 , handle);
  value->f_1c = 0;
  GT_STORE_P(value->f_14 , handle);
  value->f_10 = 0;
  r5u_callee_0042ea04(((void *) value) + 0x20, value->f_28);
  GT_STORE_P(value->f_30 , ((void *) value) + 0x24);
  value->f_34 = 0;
  GT_STORE_P(value->f_2c , ((void *) value) + 0x24);
  value->f_28 = 0;
  frame.f_2c = value->f_38;
  frame.f_28 = value->f_3c;
  frame.f_24 = value->f_40;
  value->f_38_u32 = 0;
  value->f_40_u32 = 0;
  value->f_3c = 0;
  r5u_callee_0042bbf8(frame.f_2c, frame.f_28, frame.f_30);
  if (frame.f_2c != 0)
  {
    r5u_callee2_00331254(frame.f_2c, ((frame.f_24 - frame.f_2c) >> 2) << 2, 4);
  }
  return;
}
