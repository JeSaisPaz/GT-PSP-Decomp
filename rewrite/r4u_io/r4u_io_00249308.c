/* GT PSP EBOOT 0x00249308 - leaf helper */
#include "r4u_io.h"

void r4u_io_00249308(R4uObj_00249308_value *value)
{
  R4uObj_00249308_tmp *entry;
  if (value->f_98 != 0)
  {
    r4u_callee2_00360654(value->f_98);
  }
  r4u_callee_0024c58c(GT_LOAD_P(R4uObj_00249308_tmp, value->f_78));
  entry = GT_LOAD_P(R4uObj_00249308_tmp, value->f_78);
  if (entry != 0)
  {
    r4u_callee_00418c2c(((void *) entry) + 0x14, entry->f_1c);
    r4u_callee_00360654(entry);
  }
  GT_STORE_P(value->f_78 , 0);
  r4u_callee_0032ae2c(r4u_arrs32_004f28f0);
  return;
}
