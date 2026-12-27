/* GT PSP EBOOT 0x00286cec - leaf helper */
#include "r5_up35.h"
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

void *r5_up35_00286cec(void *value, GenObj_up35_arg1_f809e4 *value2, u32 value3, u32 value4)
{
  GenFrame_00286cec frame;
  (void) value3;
  union { u32 words[2]; double value; } number = {{ value2->f_18, value2->f_1c }};
  if (!gt_script_number((char *) frame.f_5f, 0x40, number.value, 0))
  {
    gen_callee_bbf1d1_0033367c(frame.f_5f, 0x40, gen_str_004adc48, value4, value2->f_18, value2->f_1c);
  }
  gen_callee_b22c20_00381eb8(value, frame.f_5f, &frame.f_60);
  return value;
}
