/* GT PSP EBOOT 0x0024c6b8 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024c6b8(R4uObj_0024c6b8_value *value, void *value2)
{
  s32 state;
  R4uObj_0024c6b8_tmp2 *entry;
  R4uObj_0024c6b8_ptr *entry2;
  value->f_10 = value->f_8;
  if ((value2 != 0) && (value->f_28 != 0))
  {
    for (entry = GT_LOAD_P(R4uObj_0024c6b8_tmp2, value->f_20); ((void *) (((void *) value) + 0x18)) != entry; entry = r4u_callee_0035b100(entry))
    {
      entry2 = GT_LOAD_P(R4uObj_0024c6b8_ptr, entry->f_10);
      state = r4u_callee_00331fd8(GT_LOAD_P(void, entry2->f_0), value2);
      if (state == 0)
      {
        GT_STORE_P(value->f_10_ptr , (void *) entry2);
        return 1;
      }
    }

  }
  return 1;
}
