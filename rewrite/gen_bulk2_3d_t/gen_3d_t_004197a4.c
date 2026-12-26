/* GT PSP EBOOT 0x004197a4 - leaf helper */
#include "gen_bulk2_3d_t.h"

void gen_3d_t_004197a4(u32 value, u32 value2, u32 value3)
{
  GenFrame_004197a4 frame;
  (void) value2;
  gen_callee2_0026572c(frame.f_20, gt_ptr_from_u32(value2));
  gen_callee_0024f5a4(value, frame.f_20, value3, 0xffffffff, 0);
  gen_callee_00265d68(frame.f_20);
  return;
}
