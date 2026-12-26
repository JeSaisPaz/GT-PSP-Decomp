/* GT PSP EBOOT 0x002596d0 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_002596d0(R4uObj_002596d0_value *value)
{
  r4u_callee_002578b8();
  if (GT_LOAD_P(void, value->f_10_ptr) != 0)
  {
    r4u_callee2_00257930(GT_LOAD_P(void, value->f_10_ptr));
  }
  value->f_10 = 0;
  return;
}
