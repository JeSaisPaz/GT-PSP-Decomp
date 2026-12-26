/* GT PSP EBOOT 0x003153cc - leaf helper */
#include "gen_bulk2_2c_l.h"

u32 gen_2c_l_003153cc(u32 value, u32 value2)
{
  void *handle;
  handle = gen_callee2_0031535c(gt_ptr_from_u32(value), value2);
  return gen_callee_00314c78(value, handle);
}
