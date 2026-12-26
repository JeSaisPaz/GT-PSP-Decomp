/* GT PSP EBOOT 0x00374040 - leaf helper */
#include "gen_bulk2_33_i.h"

void *gen_33_i_00374040(u32 value, u32 value2)
{
  void *handle;
  handle = gen_callee_003756c4();
  return gt_ptr_from_u32(gen_callee_00373f84(handle, value, value2));
}
