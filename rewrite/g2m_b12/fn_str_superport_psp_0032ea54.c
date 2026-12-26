/* GT PSP EBOOT 0x0032ea54 - leaf helper */
#include "g2m_b12.h"
u8 *fn_str_superport_psp_0032ea54(s32 value)
{
  u8 *aux_ptr;
  aux_ptr = 0;
  if (value == 0)
  {
    aux_ptr = GT_LOAD_P(void, gen_ptr_004dcc8c);
  }
  return aux_ptr;
}
