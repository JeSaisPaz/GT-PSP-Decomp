/* GT PSP EBOOT 0x002df678 - leaf helper */
#include "gen_bulk2_2c_d.h"

void fn_sgxseq_002df678(GenObj_2c_d_arg0_c113e3 *value, s32 value2)
{
  s32 offset;
  offset = value->f_6c + 1;
  if (value->f_6c < 3)
  {
    value->f_6c = offset;
    *((u32 *) ((((void *) value) + (offset * 4)) + 0x74)) = value->f_48;
    if (value2 < 1)
    {
      value2 = -1;
    }
    *((s8 *) ((((void *) value) + offset) + 0x70)) = (s8) value2;
  }
  else
    if ((gen_data_004dbb3c & 1) != 0)
  {
    gen_callee4_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048d45c, 0x265, gen_str_0048d4f8);
  }
  return;
}
