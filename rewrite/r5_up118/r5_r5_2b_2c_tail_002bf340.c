/* GT PSP EBOOT 0x002bf340 - leaf helper */
#include "r5_up118.h"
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

void r5_r5_2b_2c_tail_002bf340(void)
{
  void *data_ptr;
  data_ptr = GT_LOAD_P(void, gen_ptr_004fbcb0);
  if (GT_LOAD_P(void, gen_ptr_004fbcb0) == 0)
  {
    return;
  }
  GT_STORE_P(gen_ptr_004fbcb0 , 0);
  callee_002bf324(data_ptr);
  return;
}
