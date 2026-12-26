/* GT PSP EBOOT 0x00254fc8 - leaf helper */
#include "r4u_st.h"

void r4u_st_00254fc8(u32 value, R4uObj_00254fc8_value2 *value2)
{
  u32 *handle;
  R4uObj_00254fc8_tmp *entry;
  (void) value;
  handle = GT_LOAD_P(void, value2->f_1c);
  if (handle == 0)
  {
    entry = GT_LOAD_P(R4uObj_00254fc8_tmp, value2->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab864);
    }
    handle = GT_LOAD_P(void, entry->f_c);
  }
  *handle = 0;
  return;
}
