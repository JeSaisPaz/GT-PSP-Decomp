/* GT PSP EBOOT 0x00298340 - leaf helper */
#include "r5u_core.h"

void r5u_core_00298340(R5uObj_00298340_value *value)
{
  R5uFrame_00298340 frame;
  R5uObj_00298340_tmp *entry;
  R5uFp_00298340_ptr word;
  void *handle;
  R5uObj_00298340_tmp *entry2;
  if (value->f_7c == '\0')
  {
    value->f_7c_u8 = 1;
    entry = r5u_callee_0028e0e0(0);
    if (entry != 0)
    {
      word = GT_LOAD_FN(R5uFp_00298340_ptr, entry->f_4);
      entry2 = entry;
      while (1)
      {
        (*word)();
        entry2 = GT_LOAD_P(R5uObj_00298340_tmp, entry2->f_10);
        if (entry2 == 0)
          break;
        word = GT_LOAD_FN(R5uFp_00298340_ptr, entry2->f_4);
      }

      word = GT_LOAD_FN(R5uFp_00298340_ptr, entry->f_8);
      while (1)
      {
        (*word)();
        entry = GT_LOAD_P(R5uObj_00298340_tmp, entry->f_10);
        if (entry == 0)
          break;
        word = GT_LOAD_FN(R5uFp_00298340_ptr, entry->f_8);
      }

    }
    r5u_callee_0029caa4(frame.f_28);
    if (((void *) (&value->f_34)) != frame.f_28)
    {
      r5u_callee_00257ad8(&value->f_34, frame.f_28[0]);
    }
    r5u_callee_002579ec(frame.f_28);
    handle = r5u_callee_00257c20(0x38, 4);
    r5u_callee_0027a914(handle, r5u_arru8_004f2f0c);
    GT_STORE_P(frame.f_30 , handle);
    r5u_callee_00257ab8(&frame.f_2c, &frame.f_30);
    if (((void *) (&value->f_38)) != (&frame.f_2c))
    {
      r5u_callee_00257ad8(&value->f_38, frame.f_2c);
    }
    r5u_callee_002579ec(&frame.f_2c);
    entry = GT_LOAD_P(R5uObj_00298340_tmp, value->f_38);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae570);
      handle = GT_LOAD_P(R5uObj_00298340_tmp, value->f_34);
    }
    else
    {
      handle = GT_LOAD_P(R5uObj_00298340_tmp, value->f_34);
    }
    r5u_callee_00277e18(entry, handle);
    entry = GT_LOAD_P(R5uObj_00298340_tmp, value->f_34);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae570);
    }
    r5u_callee_00277fd0(entry, ((void *) value) + 0x3c, r5u_arru8_004f2f38);
    entry = GT_LOAD_P(R5uObj_00298340_tmp, value->f_34);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae570);
    }
    r5u_callee_00277fd0(entry, ((void *) value) + 0x40, r5u_arru8_004f2fec);
  }
  return;
}
