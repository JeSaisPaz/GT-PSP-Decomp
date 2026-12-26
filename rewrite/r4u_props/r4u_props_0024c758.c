/* GT PSP EBOOT 0x0024c758 - leaf helper */
#include "r4u_props.h"

s32 r4u_props_0024c758(R4uObj_0024c758_object *object, s8 *object2, u32 value3)
{
  R4uFrame_0024c758 frame;
  s32 state;
  s32 result;
  void *sentinel;
  void *anchor;
  void *lock_handle;
  R4uObj_0024c758_ptr *entry;
  R4uObj_0024c758_ptr2 *entry2;
  if ((object2 == 0) || ((*object2) == '\0'))
  {
    return 0;
  }
  frame.f_40 = 0;
  sentinel = &object->pad_4[20];
  anchor = &object->pad_4[16];
  if (object->f_28 != 0)
  {
    for (entry = GT_LOAD_P(R4uObj_0024c758_ptr, object->f_20); entry != sentinel; entry = r4u_callee_0035b100(entry))
    {
      entry2 = GT_LOAD_P(R4uObj_0024c758_ptr2, entry->f_10);
      state = r4u_callee_00331fd8(GT_LOAD_P(void, entry2->f_0), object2);
      if (state == 0)
      {
        if (entry2 != 0)
        {
          r4u_callee2_0024bc60(entry2, sentinel);
          r4u_callee2_00360654(entry2);
        }
        GT_STORE_P(frame.f_3c , entry);
        lock_handle = r4u_callee_0035b444(entry, sentinel);
        r4u_callee3_00331254(lock_handle);
        object->f_28 = object->f_28 + (-1);
        break;
      }
    }
  }
  state = r4u_callee2_0035e344(0x14);
  r4u_callee2_0024bd08(state, object2);
  frame.f_40 = state;
  state = r4u_callee2_0024bb80(state, object->f_0, value3);
  if ((state == 0) || ((state = r4u_callee2_0024ba18(frame.f_40, object->f_0, value3), state == 0)))
  {
    state = frame.f_40;
    if (frame.f_40 == 0)
    {
      result = 0;
    }
    else
    {
      r4u_callee3_0024bc60(frame.f_40);
      r4u_callee_00360654(state);
      result = 0;
    }
  }
  else
  {
    r4u_callee_00418fd0(anchor, &frame.f_40);
    result = 1;
  }
  return result;
}
