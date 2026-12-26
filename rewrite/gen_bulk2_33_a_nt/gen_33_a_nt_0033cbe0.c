/* GT PSP EBOOT 0x0033cbe0 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033cbe0(u32 value, u32 value2, u32 value3, GenObj_33_a_nt_arg3_63ceed *value4, s32 value5)
{
  (void) value2;
  (void) value3;
  if (((value5 == 0xc) && (value4->f_8 < 0x20)) && ((-1) < value4->f_a))
  {
    gen_callee_0033cb48(gt_ptr_from_u32(value), (s32) ((s16) value4->f_8), (s32) value4->f_a);
    return;
  }
  return;
}
