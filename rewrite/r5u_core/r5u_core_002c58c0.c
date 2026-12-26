/* GT PSP EBOOT 0x002c58c0 - leaf helper */
#include "r5u_core.h"

void r5u_core_002c58c0(u32 value, R5uObj_002c58c0_value2 *value2)
{
  s32 *handle;
  R5uObj_002c58c0_ptr2 *entry;
  R5uObj_002c58c0_ptr3 *entry2;
  s32 *handle2;
  R5uObj_002c58c0_ptr5 *entry3;
  R5uObj_002c58c0_tmp *entry4;
  (void) value;
  entry4 = GT_LOAD_P(R5uObj_002c58c0_tmp, value2->f_4);
  if (entry4 == 0)
  {
    return;
  }
  entry = GT_LOAD_P(R5uObj_002c58c0_ptr2, entry4->f_30);
  entry3 = (void *) (&entry4->f_34);
  if (((void *) entry) == GT_LOAD_P(R5uObj_002c58c0_ptr5, entry4->f_34))
  {
    handle = GT_LOAD_P(void, entry3->f_0);
    entry = GT_LOAD_P(R5uObj_002c58c0_ptr2, entry4->f_30);
  }
  else
  {
    do
    {
      if (entry->f_0 != 0)
      {
        r5u_callee_002d1358(entry->f_0);
      }
      handle = GT_LOAD_P(void, entry3->f_0);
      entry = ((void *) entry) + 4;
    }
    while (((void *) handle) != entry);
    entry = GT_LOAD_P(R5uObj_002c58c0_ptr2, entry4->f_30);
  }
  if (((void *) entry) != handle)
  {
    do
    {
      entry2 = (void *) GT_LOAD_P(void, entry->f_0_ptr);
      handle2 = ((void *) entry) + 4;
      if (entry2 != 0)
      {
        entry->f_0 = 0;
        r5u_callee_002d1394(entry2);
        GT_LOAD_FN(R5uVfn_002c58c0_1, GT_LOAD_P(R5uVt_002c58c0_ptr3, entry2->f_0)->f_4)(entry2);
        handle = GT_LOAD_P(void, entry3->f_0);
      }
      entry = (void *) handle2;
    }
    while (handle != handle2);
  }
  r5u_callee_002c5240(entry4);
  return;
}
