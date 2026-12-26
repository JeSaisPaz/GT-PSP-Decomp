/* GT PSP EBOOT 0x00408384 - leaf helper */
#include "gen_bulk2_3d_p.h"

void *gen_3d_p_00408384(void *value, void *object2)
{
  GenFrame_00408384 frame;
  gen_callee_001f6280(frame.f_20, object2);
  gen_callee_001f68b4(value, frame.f_20);
  gen_callee_001f5b74(frame.f_20);
  return value;
}
