/* GT PSP EBOOT 0x002b79e8 - leaf helper */
#include "r5u_core.h"

s32 r5u_core_002b79e8(s8 *object)
{
  s32 state;
  R5uObj_002b79e8_ptr *entry;
  R5uObj_002b79e8_ptr2 *entry2;
  s32 offset;
  R5uObj_002b79e8_ptr3 *entry3;
  if (object == 0)
  {
    object = (void *) r5u_str_004b0374;
  }
  offset = 0;
  if (GT_LOAD_P(void, r5u_ptr_00573188) == 0)
  {
    state = 0;
    entry3 = 0;
  }
  else
  {
    entry3 = 0;
    entry2 = GT_LOAD_P(void, r5u_ptr_00573188);
    do
    {
      entry = GT_LOAD_P(R5uObj_002b79e8_ptr, entry2->f_4);
      state = GT_LOAD_FN(R5uVfn_002b79e8_1, GT_LOAD_P(R5uVt_002b79e8_ptr, entry->f_0)->f_2c)(entry, object);
      if (state != 0)
        break;
      entry2 = GT_LOAD_P(R5uObj_002b79e8_ptr2, entry2->f_0);
      offset = offset + 1;
      if (offset == 1)
      {
        entry3 = (void *) entry;
      }
    }
    while (entry2 != 0);
  }
  if (((offset == 1) && (entry3 != 0)) && (state == 0))
  {
    offset = GT_LOAD_FN(R5uVfn_002b79e8_2, GT_LOAD_P(R5uVt_002b79e8_ptr3, entry3->f_0)->f_28)(entry3);
    return offset;
  }
  return state;
}
