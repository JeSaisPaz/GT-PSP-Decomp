/* GT PSP EBOOT 0x00149094 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00149094(GenObj_r3_rows_arg0_461759 *value, s32 value2, s32 value3, u32 value4)
{
  if (value3 < 0)
  {
    value3 = 0;
  }
  value->f_dc = value3;
  gen_callee_00149038(value, value4 & 0xFFu);
  value->f_20 = 0;
  if (value2 != 0)
  {
    value->f_20 = 1;
  }
  gen_callee_00154be4(value);
  gen_callee_001553dc(value, 0xffffffff);
  gen_callee_00155f54(value, 0xffffffff);
  gen_callee_00149114(value, ((void *) value) + 0xe0);
  gen_callee_00148cac();
  return;
}
