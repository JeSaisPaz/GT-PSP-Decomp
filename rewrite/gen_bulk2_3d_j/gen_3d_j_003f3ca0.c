/* GT PSP EBOOT 0x003f3ca0 - leaf helper */
#include "gen_bulk2_3d_j.h"

void *gen_3d_j_003f3ca0(void *value, void *object2)
{
  GenFrame_003f3ca0 frame;
  gen_callee2_0020bd38(frame.f_20, object2);
  gen_callee3_00272abc((s32 *) value, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return value;
}
