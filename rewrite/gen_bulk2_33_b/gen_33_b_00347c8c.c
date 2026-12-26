/* GT PSP EBOOT 0x00347c8c - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00347c8c(u32 value, void *object2, float fvalue3)
{
  GenFrame_00347c8c frame;
  gen_callee2_00347b00(frame.f_20, object2, fvalue3);
  gen_callee_00347858(value, frame.f_20);
  return;
}
