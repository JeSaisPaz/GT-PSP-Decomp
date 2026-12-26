/* GT PSP EBOOT 0x0024ba18 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024ba18(R4uObj_0024ba18_value *value, u32 value2, u32 value3)
{
  s32 state;
  u8 *handle;
  R4uObj_0024ba18_ptr2 *entry;
  u32 offset;
  u32 offset2;
  R4uObj_0024ba18_ptr3 *entry2;
  s32 offset3;
  state = r4u_callee_00331840(0x10, ((u32) value->f_12) * ((u32) value->f_10));
  value->f_8 = state;
  if (state != 0)
  {
    offset2 = (u32) value->f_10;
    handle = r4u_callee_0036061c(offset2 << 3);
    if (offset2 != 0)
    {
      offset = 0;
      entry = (void *) handle;
      do
      {
        offset = offset + 1;
        entry->f_0 = 0;
        entry->f_1 = 0;
        entry->f_2 = 0;
        entry->f_3 = 0;
        entry->f_4 = 0;
        entry->f_6 = 0;
        entry = ((void *) entry) + 8;
      }
      while (offset != offset2);
    }
    GT_STORE_P(value->f_c , handle);
    if (handle != 0)
    {
      state = r4u_callee_0024b8b4(value, value2, value3);
      if (state == 0)
      {
        return 0;
      }
      if (0 < ((s32) r4u_data_004db56c))
      {
        entry2 = (void *) r4u_arru16_004db570;
        offset3 = 0;
        do
        {
          offset2 = (u32) (*(u16 *) (void *) &entry2->f_0);
          if (((s32) offset2) < ((s32) (entry2->f_2)))
          {
            do
            {
              r4u_callee_0024b784(value, state, offset2);
              offset2 = offset2 + 1;
            }
            while (((s32) offset2) < ((s32) ((u32) entry2->f_2)));
          }
          offset3 = offset3 + 1;
          entry2 = ((void *) entry2) + 6;
        }
        while (((s32) (__INTPTR_TYPE__) offset3) < ((s32) (__INTPTR_TYPE__) r4u_data_004db56c));
      }
      r4u_callee_0024b76c(value, state);
      return 1;
    }
  }
  return 0;
}
