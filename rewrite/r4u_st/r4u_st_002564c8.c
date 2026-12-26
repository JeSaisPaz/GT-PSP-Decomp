/* GT PSP EBOOT 0x002564c8 - leaf helper */
#include "r4u_st.h"

void *r4u_st_002564c8(R4uObj_002564c8_value *value)
{
  if (value->f_40 == '\0')
  {
    return GT_LOAD_P(void, r4u_ptr_004db7cc);
  }
  return GT_LOAD_P(void, r4u_ptr_004db7c4);
}
