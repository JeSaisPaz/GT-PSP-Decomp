/* GT PSP EBOOT 0x003d97d8 - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003d97d8(GenObj_3d_c_arg0_339e38 *value, void *value2)
{
  GenFrame_003d97d8 frame;
  s32 result;
  GenObj_3d_c_003d97d8_ptr *entry;
  if (value != value2)
  {
    result = value->f_10;
    entry = (void *) (((void *) value) + 4);
    while (1)
    {
      value = ((void *) value) + 0x1c;
      gen_callee_003d97c8(result, entry->f_10, frame.f_2f);
      if (entry->f_c != 0)
      {
        gen_callee_00331254(entry->f_c);
      }
      gen_callee_003d97b8(entry->f_0, entry->f_4, &frame.f_30);
      if (entry->f_0 != 0)
      {
        gen_callee_00331254(entry->f_0);
      }
      if (value2 == value)
        break;
      result = entry->f_28;
      entry = ((void *) entry) + 0x1c;
    }

  }
  return;
}
