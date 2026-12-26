/* GT PSP EBOOT 0x0035020c - leaf helper */
#include "gen_bulk2_33_d.h"

float gen_33_d_0035020c(void *value, u32 value2)
{
  void *handle;
  void *handle2;
  handle = GT_LOAD_P(void, gen_ptr_00569de0);
  handle2 = gen_callee_00352e20(gen_arru8_005690e0, value2);
  return gen_ray_length(gen_fdata_004dcdd0, value, handle, handle2, gen_arru8_004b2a60);
}
