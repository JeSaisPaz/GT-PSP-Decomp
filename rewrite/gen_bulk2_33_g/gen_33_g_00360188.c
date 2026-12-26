/* GT PSP EBOOT 0x00360188 - leaf helper */
#include "gen_bulk2_33_g.h"

void gen_33_g_00360188(void)
{
  GenObj_33_g_00360188_ptr *entry;
  for (entry = GT_LOAD_P(void, gen_ptr_004ddf30); entry != 0; entry = GT_LOAD_P(GenObj_33_g_00360188_ptr, entry->f_4))
  {
    gen_callee_00476ab8(entry->f_0);
  }

  GT_STORE_P(gen_ptr_004ddf30 , 0);
  return;
}
