/* GT PSP EBOOT 0x00298650 - leaf helper */
#include "r5_up83.h"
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

void r5_up83_00298650(GenObj_up83_arg0_e4f0e5 *source, u32 input)
{
  GenFrame_00298650 frame;
  GenObj_up83_00298650_tmp *node;
  void *data_ptr;
  s32 byte_position;
  callee_a875ed_003304e0(((void *) source) + 0x4c);
  node = GT_LOAD_P(GenObj_up83_00298650_tmp, source->f_74);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004ae5e0);
  }
  callee_002692d4(frame.f_20, input);
  data_ptr = (void *) GT_LOAD_P(void, node->f_18_ptr);
  if (data_ptr == GT_LOAD_P(void, node->f_1c))
  {
    callee_0038603c(((void *) node) + 0x14, data_ptr, frame.f_20);
  }
  else
  {
    byte_position = 0;
    if (data_ptr != 0)
    {
      callee_00272abc(data_ptr, frame.f_20);
      byte_position = node->f_18;
    }
    node->f_18 = byte_position + 4;
  }
  callee_002579ec(frame.f_20);
  callee_bdf83c_0033057c(((void *) source) + 0x4c);
  return;
}
