/* GT PSP EBOOT 0x00254e68 - leaf helper */
#include "r4u_st.h"

void r4u_st_00254e68(u32 value, R4uObj_00254e68_value2 *value2, R4uObj_00254e68_object3 *object3)
{
  R4uObj_00254e68_object3 *entry;
  R4uObj_00254e68_tmp *entry2;
  void *handle;
  (void) value;
  entry = GT_LOAD_P(R4uObj_00254e68_object3, value2->f_1c);
  if (entry == 0)
  {
    entry2 = GT_LOAD_P(R4uObj_00254e68_tmp, value2->f_18);
    if (entry2 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab864);
    }
    entry = GT_LOAD_P(R4uObj_00254e68_object3, entry2->f_c);
  }
  entry2 = GT_LOAD_P(R4uObj_00254e68_tmp, object3->f_0);
  handle = GT_LOAD_P(R4uObj_00254e68_tmp, entry->f_0);
  if (entry2 != 0)
  {
    r4u_callee2_00257a28(entry2);
  }
  if (handle != 0)
  {
    r4u_callee_00257970(handle);
  }
  GT_STORE_P(entry->f_0 , entry2);
  return;
}
