/* GT PSP EBOOT 0x002ee19c - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002ee19c(GenObj_2c_f_arg0_109bde *value, u32 value2)
{
  GenFrame_002ee19c frame;
  gen_callee_00352a00(1);
  gen_callee_003529a0();
  gen_callee_003527f4(frame.f_50);
  frame.f_18 = frame.f_18 * value->f_20;
  gen_callee_003528dc(frame.f_50);
  gen_callee_00352a00(0);
  gen_callee_002ee2a4(value, value2);
  gen_callee_00352a00(1);
  gen_callee_00352940();
  gen_callee_00352a00(0);
  if (((u8) value->f_24) != '\0')
  {
    gen_callee_00354218(4);
  }
  return;
}
