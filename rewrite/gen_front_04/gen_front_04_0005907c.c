/* GT PSP EBOOT 0x0005907c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005907c(GenObj_front_04_arg0_991d02 *object)
{
  GenObj_front_04_0005907c_tmp *entry;
  s32 state;
  GenObj_front_04_0005907c_ptr *entry2;
  s32 result;
  s32 offset;
  s32 offset2;
  entry2 = GT_LOAD_P(GenObj_front_04_0005907c_ptr, object->f_0);
  if (0 < entry2->f_4)
  {
    offset2 = 0;
    offset = 0;
    entry = GT_LOAD_P(GenObj_front_04_0005907c_tmp, entry2->f_0);
    while (1)
    {
      offset2 = offset2 + 1;
      entry = ((void *) entry) + offset;
      offset = offset + 0x188;
      if ((entry->f_16 != '\0') && ((state = entry->f_1c, state != (-1))))
      {
        result = entry->f_20;
        if (entry->f_20 == (-1))
        {
          result = state;
        }
        gen_callee_0240f8_0005aa04(GT_LOAD_P(s32, object->f_4), state, result);
        entry2 = GT_LOAD_P(GenObj_front_04_0005907c_ptr, object->f_0);
      }
      if (entry2->f_4 <= offset2)
        break;
      entry = GT_LOAD_P(GenObj_front_04_0005907c_tmp, entry2->f_0);
    }

  }
  return;
}
