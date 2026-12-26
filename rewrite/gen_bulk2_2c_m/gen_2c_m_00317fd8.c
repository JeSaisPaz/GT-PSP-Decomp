/* GT PSP EBOOT 0x00317fd8 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00317fd8(GenObj_2c_m_arg0_6efc6b *value, u32 value2)
{
  gen_callee2_00324dcc(gt_u32_from_ptr(value));
  gen_callee_00317b00(((void *) value) + 0x28);
  gen_callee_00317c10(((void *) value) + 0x78);
  value->f_84 = 0;
  value->f_88 = 0;
  value->f_8c = 0;
  value->f_90 = 0;
  gen_callee_00316fb8(((void *) value) + 0x98);
  gen_callee_00316ff4(((void *) value) + 0x98, value2, 0x411a, 0);
  return;
}
