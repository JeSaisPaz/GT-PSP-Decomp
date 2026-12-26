/* GT PSP EBOOT 0x0025d59c - leaf helper */
#include "r4u_rest.h"

u32 r4u_rest_0025d59c(R4uObj_0025d59c_value *value, s32 value2)
{
  u32 result;
  if (value2 < 1)
  {
    return 0;
  }
  result = r4u_callee_0026e73c(GT_LOAD_P(void, value->f_3c), value2);
  return result;
}
