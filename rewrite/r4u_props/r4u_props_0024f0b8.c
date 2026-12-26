/* GT PSP EBOOT 0x0024f0b8 - leaf helper */
#include "r4u_props.h"

void *r4u_props_0024f0b8(R4uObj_0024f0b8_value *value)
{
  if (value->f_58 == '\0')
  {
    return GT_LOAD_P(void, r4u_ptr_004db7c8);
  }
  return GT_LOAD_P(void, r4u_ptr_004db7c4);
}
