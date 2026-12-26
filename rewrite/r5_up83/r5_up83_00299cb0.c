/* GT PSP EBOOT 0x00299cb0 - leaf helper */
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

void *r5_up83_00299cb0(s8 source)
{
  void *data_ptr;
  if (source == '\0')
  {
    if (GT_LOAD_P(void, gen_ptr_004fb6ec) != 0)
    {
      return GT_LOAD_P(void, gen_ptr_004fb6ec);
    }
    data_ptr = callee_00257c20(0x80, 4);
    callee_00299be0(data_ptr);
    GT_STORE_P(gen_ptr_004fb6ec , data_ptr);
  }
  else
  {
    GT_STORE_P(gen_ptr_004fb6ec , 0);
  }
  return GT_LOAD_P(void, gen_ptr_004fb6ec);
}
