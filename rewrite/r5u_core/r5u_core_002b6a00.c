/* GT PSP EBOOT 0x002b6a00 - leaf helper */
#include "r5u_core.h"

void r5u_core_002b6a00(R5uObj_002b6a00_object *object)
{
  s8 *cursor;
  u32 result;
  s8 *handle;
  R5uFp_002b6a00_ptr3 word;
  s32 state;
  u32 offset;
  u32 offset2;
  s32 *handle2;
  handle2 = ((void *) object) + 0x14;
  r5u_callee_00330888(handle2);
  cursor = r5u_callee_0036061c(r5u_data_004fba6c + r5u_data_004fba68);
  r5u_callee_00327828(r5u_arrs32_004fba54, cursor);
  if ((r5u_data_004fba68 + r5u_data_004fba6c) != 0)
  {
    handle = cursor;
    offset = 0;
    do
    {
      offset2 = offset + 1;
      if ((*handle) == '\0')
      {
        word = GT_LOAD_FN(R5uFp_002b6a00_ptr3, GT_LOAD_P(R5uVt_002b6a00_object, object->f_0)->f_28);
        result = r5u_callee_004383c8(r5u_arru8_004fba54, offset);
        (*word)(object, result);
      }
      handle = cursor + offset2;
      offset = offset2;
    }
    while (offset2 < ((u32) (r5u_data_004fba68 + r5u_data_004fba6c)));
  }
  if (cursor != 0)
  {
    r5u_callee_00360654(cursor);
  }
  r5u_callee_00330b24(handle2);
  state = object->f_40;
  object->f_40 = 0;
  if (state == 0)
  {
    return;
  }
  object->f_4c = 0;
  r5u_callee_00324c74(handle2);
  r5u_callee_0031799c(state);
  return;
}
