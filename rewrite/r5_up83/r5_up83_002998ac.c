/* GT PSP EBOOT 0x002998ac - leaf helper */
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

void *r5_up83_002998ac(void *source, GenObj_up83_arg1_173972 *input, u32 target)
{
  void *data_ptr;
  callee_a875ed_003304e0(((void *) input) + 0x4c);
  callee_807329_00272ab4(source, gen_arrs32_004f2ed8);
  data_ptr = GT_LOAD_P(void, input->f_38);
  if (data_ptr == 0)
  {
    callee_00257b7c(gen_str_004ae570);
  }
  callee_00277fd0(data_ptr, source, target);
  callee_bdf83c_0033057c(((void *) input) + 0x4c);
  return source;
}
