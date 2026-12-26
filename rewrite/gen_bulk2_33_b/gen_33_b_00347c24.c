/* GT PSP EBOOT 0x00347c24 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00347c24(u32 value, void *object2)
{
  GenFrame_00347c24 frame;
  gen_callee_00347b74(frame.f_20, object2);
  gen_callee_00347858(value, frame.f_20);
  return;
}
