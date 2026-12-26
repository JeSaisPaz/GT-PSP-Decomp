/* GT PSP EBOOT 0x002594a0 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_002594a0(R4uObj_002594a0_value *value, void *value2)
{
  if (value2 != 0)
  {
    r4u_callee_00257a08(value2);
  }
  if (GT_LOAD_P(void, value->f_10) != 0)
  {
    r4u_callee_00257930(GT_LOAD_P(void, value->f_10));
  }
  GT_STORE_P(value->f_10 , value2);
  return;
}
