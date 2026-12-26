/* GT PSP EBOOT 0x0024c58c - leaf helper */
#include "r4u_props.h"

void r4u_props_0024c58c(R4uObj_0024c58c_object *object)
{
  void *cursor;
  if (GT_LOAD_P(void, object->f_c) != 0)
  {
    r4u_callee_0024d4dc(GT_LOAD_P(void, object->f_c));
    cursor = GT_LOAD_P(void, object->f_c);
    if (cursor != 0)
    {
      r4u_callee_003306b4(cursor + 0x30);
      r4u_callee2_00360654(cursor);
    }
  }
  cursor = GT_LOAD_P(void, object->f_8);
  if (cursor != 0)
  {
    r4u_callee_0024bc60(cursor);
    r4u_callee2_00360654(cursor);
  }
  if (object->f_4 != 0)
  {
    sceFontDoneLib(object->f_4);
  }
  if (object->f_0 == 0)
  {
    return;
  }
  sceFontDoneLib(object->f_0);
  return;
}
