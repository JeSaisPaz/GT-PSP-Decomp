/* GT PSP EBOOT 0x003e2098 - leaf helper */
#include "gen_bulk2_3d_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_3d_retry_003e2098(void *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_003e2098 frame;
  GenObj_3d_retry_003e2098_ptr *entry;
  (void) value2;
  gen_callee_3ddc9c_00265b3c(frame.f_28, gt_ptr_from_u32(value2));
  entry = gen_callee_583cf8_00257c20(0x1c, 4);
  gen_callee_e38b70_0026e5a0(entry, frame.f_28);
  GT_STORE_P(entry->f_0 , gen_tbl_004c95d8);
  entry->f_14 = value3;
  entry->f_18 = value4;
  gen_callee_00f46b_00265d68(frame.f_28);
  GT_STORE_P(frame.f_30 , entry);
  gen_callee_6893d4_00259414(frame.f_2c, &frame.f_30);
  gen_callee_a1b580_002785c8(value, frame.f_2c);
  gen_callee_3403e7_002579ec(frame.f_2c);
  return;
}
