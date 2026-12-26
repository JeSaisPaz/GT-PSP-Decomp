/* GT PSP EBOOT 0x0029ba9c - leaf helper */
#include "r5_up84.h"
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

void *r5_up84_0029ba9c(void *source, void *input)
{
  GenFrame_0029ba9c frame;
  GenObj_up84_0029ba9c_ptr *node;
  void *data_ptr;
  if (input == 0)
  {
    callee_00272aac(source, (void *) gen_arru8_004f2ed8);
  }
  else
  {
    callee_00299d14(&frame.f_2c, gen_arru8_004f2ed8);
    callee_00272aa0(frame.f_28);
    if (frame.f_2c == 0)
    {
      callee_00257b7c(gen_str_004ae77c);
    }
    node = callee_00297d30(frame.f_2c);
    data_ptr = GT_LOAD_P(void, node->f_0);
    if (data_ptr == 0)
    {
      callee_00257b7c(gen_str_004ae784);
    }
    callee_00265b3c(frame.f_30, input);
    callee_00277fd0(data_ptr, frame.f_28, frame.f_30);
    callee_00265d68(frame.f_30);
    callee_00272abc(source, frame.f_28);
    callee_3403e7_002579ec(frame.f_28);
    callee_5725f3_002579ec(&frame.f_2c);
  }
  return source;
}
