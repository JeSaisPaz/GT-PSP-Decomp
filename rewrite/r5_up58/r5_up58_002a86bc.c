/* GT PSP EBOOT 0x002a86bc - leaf helper */
#include "r5_up58.h"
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

void *r5_up58_002a86bc(void *source, u32 input, GenObj_up58_arg2_13b974 *target)
{
  GenFrame_002a86bc frame;
  s8 *data_ptr;
  GenObj_up58_002a86bc_tmp *node;
  (void) input;
  data_ptr = GT_LOAD_P(void, target->f_1c);
  if (data_ptr == 0)
  {
    node = GT_LOAD_P(GenObj_up58_002a86bc_tmp, target->f_18);
    if (node == 0)
    {
      callee_00257b7c(gen_str_004af2d4);
    }
    data_ptr = GT_LOAD_P(void, node->f_c);
  }
  callee_00293a6c(frame.f_20, (*data_ptr) != '\0');
  callee_00272abc(source, frame.f_20);
  callee_3403e7_002579ec(frame.f_20);
  return source;
}
