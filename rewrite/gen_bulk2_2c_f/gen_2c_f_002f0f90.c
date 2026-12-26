/* GT PSP EBOOT 0x002f0f90 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f0f90(GenObj_2c_f_arg0_08ffd8 *value, s32 value2)
{
  u8 word;
  gen_callee_003304e0(gen_arru8_005430c4);
  if ((*((s8 *) ((((void *) value) + value2) + 0x424))) == '\0')
  {
    gen_callee_00354b10(0);
  }
  else
  {
    if ((value->f_427 == '\0') || (value->f_426 == '\0'))
    {
      gen_callee_0034ed58((((void *) value) + (value2 * 0xd4)) + 0x2c);
      word = value->f_427_u8;
    }
    else
    {
      gen_callee_0034ed58((((void *) value) + (value2 * 0xd4)) + 0x1d4);
      word = value->f_427_u8;
    }
    value->f_426_u8 = word;
  }
  gen_callee_0033057c(gen_arru8_005430c4);
  return;
}
