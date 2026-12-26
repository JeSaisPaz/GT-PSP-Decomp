/* GT PSP EBOOT 0x002980a8 - leaf helper */
#include "r5u_core.h"

R5uObj_002980a8_object *fn_str_hbinaryreader_002980a8(R5uObj_002980a8_object *object, s32 value2, s8 value3)
{
  R5uFrame_002980a8 frame;
  R5uObj_002980a8_ptr *entry;
  u32 *cursor;
  u32 result;
  R5uObj_002980a8_tmp2 *entry2;
  s32 count;
  entry = r5u_callee_00257c20(0xa4, 4);
  r5u_callee_0027a88c(entry, r5u_arru8_004f2fdc);
  GT_STORE_P(entry->f_0 , r5u_tbl_004b2fe0);
  count = 0x19;
  cursor = (u32 *) entry + 0xf;
  entry->f_38 = 0;
  do
  {
    count = count - 1;
    *cursor = 0;
    cursor = cursor + 1;
  }
  while (count != (-1));
  GT_STORE_P(frame.f_30[0] , entry);
  r5u_callee_00257ab8(object, frame.f_30);
  if (value3 == '\0')
  {
    entry2 = GT_LOAD_P(R5uObj_002980a8_tmp2, object->f_0);
    if (entry2 == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae578);
    }
    result = r5u_callee_0028e19c();
    entry2->f_c = result;
  }
  else
  {
    r5u_callee2_003304e0(value2 + 0x4c);
    entry2 = r5u_callee_00257c20(0xc, 4);
    if ((((void *) entry2) + 8) != 0)
    {
      r5u_callee_00257a78(((void *) entry2) + 8, object);
    }
    r5u_callee_00358078(entry2, value2 + 0x2c);
    r5u_callee2_0033057c(value2 + 0x4c);
  }
  return object;
}
