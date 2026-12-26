/* GT PSP EBOOT 0x002b5ef0 - leaf helper */
#include "r5u_core.h"

R5uObj_002b5ef0_ptr2 *r5u_core_002b5ef0(u32 value)
{
  s32 state;
  R5uObj_002b5ef0_ptr *entry;
  R5uObj_002b5ef0_ptr2 *entry2;
  entry = GT_LOAD_P(void, r5u_ptr_004fba24);
  while (1)
  {
    if (entry == 0)
    {
      return 0;
    }
    entry2 = GT_LOAD_P(R5uObj_002b5ef0_ptr2, entry->f_0);
    state = GT_LOAD_FN(R5uVfn_002b5ef0_1, GT_LOAD_P(R5uVt_002b5ef0_ptr2, entry2->f_0)->f_24)(entry2, value);
    if (state != 0)
      break;
    entry = GT_LOAD_P(R5uObj_002b5ef0_ptr, entry->f_8);
  }

  return entry2;
}
