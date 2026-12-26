/* GT PSP EBOOT 0x00295050 - leaf helper */
#include "r5_up80.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up80_00295050(void *source, GenObj_up80_arg1_e6c0eb *input)
{
  GenFrame_00295050 frame;
  if (input->f_14 == input->f_18)
  {
    callee_31895c_00272aa0(source, input->f_14);
  }
  else
  {
    gen_callee_fdebd6_fixd25371_00272abc(frame.f_20, input->f_14);
    callee_0042a0ac(&input->f_14, GT_LOAD_P(void, input->f_14_ptr));
    callee_fdebd6_00272abc(source, frame.f_20);
    callee_3403e7_002579ec(frame.f_20);
  }
  return source;
}
