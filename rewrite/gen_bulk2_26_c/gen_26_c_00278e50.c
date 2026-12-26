/* GT PSP EBOOT 0x00278e50 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_00278e50(void *value, s32 *object2)
{
  GenFrame_00278e50 frame;
  u32 result;
  s32 state;
  state = *object2;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_004ad360);
  }
  result = gen_callee_00277cc0(state);
  gen_callee_00277544(frame.f_20, result, object2);
  gen_callee_002785c8(value, frame.f_20);
  gen_callee2_002579ec(frame.f_20);
  return;
}
