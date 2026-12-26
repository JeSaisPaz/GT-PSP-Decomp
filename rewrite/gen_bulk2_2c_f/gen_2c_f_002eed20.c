/* GT PSP EBOOT 0x002eed20 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002eed20(void *object1)
{
  GenFrame_002eed20 frame;
  GenObj_2c_f_002eed20_ptr *entry;
  entry = gen_callee3_002ee96c(object1);
  frame.f_1c = entry->f_0;
  entry->f_0 = 0;
  frame.f_18 = entry->f_4;
  entry->f_4 = 0;
  frame.f_14 = entry->f_8;
  entry->f_8 = 0;
  gen_callee_0043b8bc(frame.f_1c, frame.f_18, frame.f_20);
  if (frame.f_1c != 0)
  {
    gen_callee3_00331254(frame.f_1c);
  }
  return;
}
