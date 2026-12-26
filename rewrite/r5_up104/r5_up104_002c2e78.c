/* GT PSP EBOOT 0x002c2e78 - leaf helper */
#include "r5_up104.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up104_002c2e78(u32 source, GenObj_up104_arg1_69f914 *input, u8 *source_object, float *target_object, u32 *owner_object)
{
  (void) source;
  if (input == 0)
  {
    callee_002b5ed0(source, gt_u32_from_ptr(input), source_object, target_object, owner_object);
    return;
  }
  callee_00330888(((void *) input) + 8);
  if (source_object != 0)
  {
    *source_object = input->f_569 ^ 1;
  }
  if (target_object != 0)
  {
    *target_object = GenDivF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(input->f_5a8)), 44100.0f);
  }
  if (owner_object != 0)
  {
    *owner_object = input->f_5b8;
  }
  callee_00330b24(((void *) input) + 8);
  return;
}
