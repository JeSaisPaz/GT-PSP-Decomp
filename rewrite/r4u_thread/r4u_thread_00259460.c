/* GT PSP EBOOT 0x00259460 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00259460(R4uObj_00259460_value *value, void *value2)
{
  R4uObj_00259460_tmp *entry;
  entry = GT_LOAD_P(R4uObj_00259460_tmp, value->f_10);
  if ((entry == 0) || (entry->f_4 == 0))
  {
    entry = 0;
  }
  if (entry == value2)
  {
    r4u_callee_0026623c(((void *) value) + 0xc, r4u_arrs32_004f2fdc);
    return;
  }
  return;
}
