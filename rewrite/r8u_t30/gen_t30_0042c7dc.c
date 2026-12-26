/* GT PSP EBOOT 0x0042c7dc - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_0042c7dc(void *value, u32 value2, u32 value3)
{
  GenFrame_0042c7dc frame;
  GenObj_t30_0042c7dc_ptr *entry;
  (void) value2;
  gen_callee_00265b3c(frame.f_28, gt_ptr_from_u32(value2));
  entry = gen_callee2_00257c20(0x18, 4);
  gen_callee_0026e5a0(entry, frame.f_28);
  GT_STORE_P(entry->f_0 , gen_tbl_004d0fd0);
  entry->f_14 = value3;
  gen_callee_00265d68(frame.f_28);
  GT_STORE_P(frame.f_30 , entry);
  gen_callee_00259414(frame.f_2c, &frame.f_30);
  gen_callee_002785c8(value, frame.f_2c);
  gen_callee3_002579ec(frame.f_2c);
  return;
}
