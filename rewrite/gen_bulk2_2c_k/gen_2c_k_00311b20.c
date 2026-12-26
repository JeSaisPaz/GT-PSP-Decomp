/* GT PSP EBOOT 0x00311b20 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00311b20(s32 value, s32 value2)
{
  GenObj_2c_k_00311b20_ptr *entry;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      entry = (void *) gen_arru32_0054b8a8;
      gen_data_0054b8a8 = 0;
      while (1)
      {
        entry->f_4 = 0;
        entry = ((void *) entry) + 8;
        if (((void *) entry) == ((void *) (gen_arru32_0054b8a8 + 0x400)))
          break;
        entry->f_0 = 0;
      }

      gen_callee_00324dcc(gen_arru8_0054b880);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00324dc4(gen_arru8_0054b880);
    return;
  }
  return;
}
