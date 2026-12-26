/* GT PSP EBOOT 0x002cfa14 - leaf helper */
#include "gen_bulk2_2c_a.h"

s32 gen_2c_a_002cfa14(GenObj_2c_a_arg0_c35704 *value, void *value2)
{
  GenObj_2c_a_002cfa14_ptr *entry;
  s32 state;
  GenObj_2c_a_002cfa14_ptr2 *entry2;
  s32 offset;
  s32 state2;
  state2 = value->f_18;
  if (state2 == 0)
  {
    label_1:
    offset = -1;

  }
  else
  {
    entry2 = GT_LOAD_P(GenObj_2c_a_002cfa14_ptr2, value->f_1c);
    offset = 0;
    entry = GT_LOAD_P(GenObj_2c_a_002cfa14_ptr, entry2->f_0);
    while (1)
    {
      entry2 = ((void *) entry2) + 4;
      state = gen_callee2_00331fd8(GT_LOAD_P(void, entry->f_0), value2);
      if (state == 0)
        break;
      offset = offset + 1;
      if (offset == state2)
        goto label_1;
      entry = GT_LOAD_P(GenObj_2c_a_002cfa14_ptr, entry2->f_0);
    }

  }
  return offset;
}
