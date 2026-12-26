/* GT PSP EBOOT 0x003e0008 - leaf helper */
#include "gen_bulk2_3d_d.h"

void gen_3d_d_003e0008(GenObj_3d_d_arg0_8886bb *value)
{
  GenObj_3d_d_003e0008_tmp *entry;
  GenObj_3d_d_003e0008_tmp *next;
  gen_callee_003304e0(((void *) value) + 0xc);
  for (entry = (void *) GT_LOAD_P(void, value->f_4_ptr); entry != 0; entry = next)
  {
    next = GT_LOAD_P(GenObj_3d_d_003e0008_tmp, entry->f_8);
    gen_callee2_00360654(entry);
  }
  entry = (void *) GT_LOAD_P(void, value->f_8_ptr);
  value->f_4 = 0;
  for (; entry != 0; entry = next)
  {
    next = GT_LOAD_P(GenObj_3d_d_003e0008_tmp, entry->f_8);
    gen_callee2_00360654(entry);
  }
  value->f_8 = 0;
  gen_callee_0033057c(((void *) value) + 0xc);
  return;
}
