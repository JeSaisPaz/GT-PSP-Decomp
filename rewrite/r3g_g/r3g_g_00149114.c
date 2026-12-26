/* GT PSP EBOOT 0x00149114 - leaf helper */
#include "r3g_g.h"

void r3g_g_00149114(s32 value, void *value2)
{
  u32 tmp;
  if (value == 0)
  {
    r3g_callee_001426a0(value2, 0xffffffff, 1);
  }
  else
  {
    tmp = r3g_callee_00149048(gt_ptr_from_u32(value));
    r3g_callee_001426a0(value2, tmp, 1);
  }
  r3g_callee_0015be28(value);
  r3g_callee_001554d8();
  r3g_callee_0014a678();
  r3g_callee_0015aef8(&r3g_data_004ef5f0, &r3g_data_004da700, 4, 2);
  r3g_callee_00154354();
  r3g_callee_00150898();
  r3g_callee_0014d3d8();
  r3g_callee_0015471c();
  r3g_callee_00157454();
  r3g_callee_001415e0();
  r3g_callee_00150f2c();
  r3g_callee_0014df24(value, 0);
  r3g_callee_00137a0c();
  return;
}
