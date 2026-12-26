/* GT PSP EBOOT 0x002d7ad0 - leaf helper */
#include "gen_bulk2_2c_c.h"

void gen_2c_c_002d7ad0(void)
{
  GenObj_2c_c_002d7ad0_tmp *entry;
  while (1)
  {
    entry = 0;
    if ((-1) < (*((s32 *) (GT_LOAD_P(void, gen_ptr_0053c638) + 8))))
    {
      entry = GT_LOAD_P(void, gen_ptr_0053c638);
    }
    if (entry == 0)
      break;
    gen_callee_002d7a04(entry->f_8);
  }

  return;
}
