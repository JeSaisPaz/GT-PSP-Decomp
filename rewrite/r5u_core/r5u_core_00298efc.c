/* GT PSP EBOOT 0x00298efc - leaf helper */
#include "r5u_core.h"

void r5u_core_00298efc(R5uObj_00298efc_value *value)
{
  R5uFrame_00298efc frame;
  R5uObj_00298efc_tmp *entry;
  R5uVt_00298efc_tmp2 *entry2;
  u32 result;
  void *handle;
  r5u_callee_002578b8();
  r5u_callee_00277e84();
  entry = (void *) (&value->f_24);
  if (((u8) value->f_7c) != '\0')
  {
    handle = GT_LOAD_P(R5uObj_00298efc_tmp, value->f_24);
    value->f_7c_u8 = 0;
    if (entry != handle)
    {
      entry2 = GT_LOAD_P(void, value->f_28);
      while (1)
      {
        GT_LOAD_FN(R5uVfn_00298efc_1, entry2->f_8)(1);
        entry = GT_LOAD_P(R5uObj_00298efc_tmp, entry->f_4);
        if (handle == entry)
          break;
        entry2 = (void *) GT_LOAD_P(R5uObj_00298efc_tmp, entry->f_4);
      }

    }
    r5u_callee2_00257ab8(frame.f_2c, r5u_arrs32_004f2ed8);
    if ((((void *) value) + 0x78) != frame.f_2c)
    {
      r5u_callee_00257ad8(((void *) value) + 0x78, frame.f_2c[0]);
    }
    r5u_callee_002579ec(frame.f_2c);
    r5u_callee2_00257ab8(&frame.f_30, r5u_arrs32_004f2ed8);
    if ((((void *) value) + 0x74) != (&frame.f_30))
    {
      r5u_callee_00257ad8(((void *) value) + 0x74, frame.f_30);
    }
    r5u_callee_002579ec(&frame.f_30);
    r5u_callee2_00257ab8(&frame.f_34, r5u_arrs32_004f2ed8);
    if ((((void *) value) + 0x40) != (&frame.f_34))
    {
      r5u_callee_00257ad8(((R5uObj_00298efc_value *) ((void *) value + 0x40)), frame.f_34);
    }
    r5u_callee_002579ec(&frame.f_34);
    r5u_callee2_00257ab8(&frame.f_38, r5u_arrs32_004f2ed8);
    if (((void *) (((R5uObj_00298efc_value *) ((void *) value + 0x3c)))) != (&frame.f_38))
    {
      r5u_callee_00257ad8(((R5uObj_00298efc_value *) ((void *) value + 0x3c)), frame.f_38);
    }
    r5u_callee_002579ec(&frame.f_38);
    r5u_callee2_00257ab8(&frame.f_3c, r5u_arrs32_004f2ed8);
    if (((void *) (((R5uObj_00298efc_value *) ((void *) value + 0x38)))) != (&frame.f_3c))
    {
      r5u_callee_00257ad8(((R5uObj_00298efc_value *) ((void *) value + 0x38)), frame.f_3c);
    }
    r5u_callee_002579ec(&frame.f_3c);
    r5u_callee2_00257ab8(&frame.f_40, r5u_arrs32_004f2ed8);
    if (((void *) (((R5uObj_00298efc_value *) ((void *) value + 0x34)))) != (&frame.f_40))
    {
      r5u_callee_00257ad8(((R5uObj_00298efc_value *) ((void *) value + 0x34)), frame.f_40);
    }
    entry = (void *) (((R5uObj_00298efc_value *) ((void *) value + 0x2c)));
    r5u_callee_002579ec(&frame.f_40);
    r5u_callee_0042b9f0(entry);
    GT_STORE_P(value->f_30 , entry);
    handle = ((R5uObj_00298efc_value *) ((void *) value + 0x10));
    GT_STORE_P(value->f_2c , entry);
    entry = GT_LOAD_P(R5uObj_00298efc_tmp, value->f_18);
    if (entry == handle)
    {
      result = value->f_14;
    }
    else
    {
      do
      {
        entry = r5u_callee_0035b100(entry);
      }
      while (entry != handle);
      result = value->f_14;
    }
    r5u_callee_0042c1b0(((R5uObj_00298efc_value *) ((void *) value + 0xc)), result);
    GT_STORE_P(value->f_1c , handle);
    value->f_20 = 0;
    GT_STORE_P(value->f_18 , handle);
    value->f_14 = 0;
  }
  return;
}
