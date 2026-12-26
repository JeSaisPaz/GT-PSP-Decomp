/* GT PSP EBOOT 0x00315814 - leaf helper */
#include "gen_bulk2_2c_l.h"

void *gen_2c_l_00315814(void *value, u32 value2, void *value3, u32 value4)
{
  GenFrame_00315814 frame;
  (void) value2;
  gen_callee5_00314a58(frame.f_40, gt_ptr_from_u32(value2));
  gen_callee_003156b8(frame.f_34, frame.f_40, value3, value4);
  gen_callee2_00314a58(value, frame.f_34);
  gen_callee2_00314a98(frame.f_34);
  gen_callee2_00314a98(frame.f_40);
  return value;
}
