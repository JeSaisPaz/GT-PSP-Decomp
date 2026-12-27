/* GT PSP EBOOT 0x0026bc50 - leaf helper */
#include "r5_up26.h"
#include "../include/gt_script.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up26_0026bc50(void *source, GenObj_up26_arg1_4d9e03 *input, s32 target)
{
  GenFrame_0026bc50 frame;
  s32 status;
  if (GT_SCRIPT_FAIL((u32) target > ((const u32 *) GT_LOAD_P(void, input->f_14))[-3], "reads past the end of a text"))
  {
    *(u32 *) source = 0;
    return source;
  }
  callee_00420838(&frame.f_1c, 1, (s32) (*((s8 *) (((void *) GT_LOAD_P(void, input->f_14)) + target))), frame.f_1f);
  callee_90caa8_002692d4(frame.f_18, &frame.f_1c);
  callee_00272abc(source, frame.f_18);
  callee_3403e7_002579ec(frame.f_18);
  if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_20);
  }
  return source;
}
