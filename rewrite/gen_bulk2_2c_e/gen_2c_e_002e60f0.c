/* GT PSP EBOOT 0x002e60f0 - leaf helper */
#include "gen_bulk2_2c_e.h"

s32 gen_2c_e_002e60f0(s32 *object, void *value2, s32 value3)
{
  GenObj_2c_e_002e60f0_ptr *entry;
  s32 state;
  s32 offset;
  s32 index;
  if ((*object) != 0)
  {
    entry = (void *) object;
    offset = 0;
    do
    {
      state = gen_callee_00331fd8(GT_LOAD_P(void, entry->f_0), value2);
      index = offset + 1;
      if (state == 0)
      {
        return offset;
      }
      entry = (void *) (object + index);
      offset = index;
    }
    while (object[index] != 0);
  }
  return value3;
}
