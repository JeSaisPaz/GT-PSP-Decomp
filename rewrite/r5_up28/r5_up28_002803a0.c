/* GT PSP EBOOT 0x002803a0 - leaf helper */
#include "r5_up28.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up28_002803a0(void *value, u32 value2)
{
  GenFrame_002803a0 frame;
  void *handle;
  s32 state;
  gen_callee_58b1fe_002a75dc(frame.f_1c);
  gen_callee_5ea4bc_002a7940(frame.f_1c, ((u64) ((u32 *) gt_ptr_from_u32(value2))[7] << 0x20) | ((u32 *) gt_ptr_from_u32(value2))[6]);
  handle = gen_callee_36b104_002a7540(frame.f_1c);
  gen_callee_5728a8_00384f44(value, handle);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
  }
  return value;
}
