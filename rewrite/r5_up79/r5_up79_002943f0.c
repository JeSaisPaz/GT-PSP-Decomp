/* GT PSP EBOOT 0x002943f0 - leaf helper */
#include "r5_up79.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up79_002943f0(void *source, GenObj_up79_arg1_23e5b5 *input)
{
  GenFrame_002943f0 frame;
  if (input->f_14 == input->f_18)
  {
    callee_31895c_00272aa0(source, input->f_18 + (-4));
  }
  else
  {
    callee_d1122f_00272abc(frame.f_20, (void *) ((__INTPTR_TYPE__) (input->f_18 + (-4))));
    input->f_18 = input->f_18 + (-4);
    callee_1b47d3_002579ec((void *) ((__INTPTR_TYPE__) input->f_18));
    callee_fdebd6_00272abc(source, frame.f_20);
    callee_3403e7_002579ec(frame.f_20);
  }
  return source;
}
