/* GT PSP EBOOT 0x002b100c - leaf helper */
#include "r5u_core.h"

void *r5u_core_002b100c(R5uObj_002b100c_value *value)
{
  R5uObj_002b100c_ptr *entry;
  R5uObj_002b100c_ptr2 *entry2;
  u32 result;
  u32 *handle;
  u32 *handle2;
  handle2 = (void *) (&value->f_1c);
  entry = GT_LOAD_P(R5uObj_002b100c_ptr, value->f_1c);
  if (entry == GT_LOAD_P(void, value->f_20))
  {
    handle = GT_LOAD_P(void, value->f_20);
    result = *handle2;
  }
  else
  {
    do
    {
      entry2 = GT_LOAD_P(R5uObj_002b100c_ptr2, entry->f_0);
      entry = ((void *) entry) + 4;
      GT_LOAD_FN(R5uVfn_002b100c_1, GT_LOAD_P(R5uVt_002b100c_ptr2, entry2->f_0)->f_c)(entry2);
      handle = GT_LOAD_P(void, value->f_20);
    }
    while (((void *) handle) != entry);
    result = *handle2;
  }
  return gt_ptr_from_u32(r5u_callee_00433a54(handle2, result, handle));
}
