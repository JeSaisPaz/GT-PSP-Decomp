/* GT PSP EBOOT 0x002656e4 - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up21_002656e4(GT_PTR32(void) *source_object)
{
  void *data_ptr;
  data_ptr = GT_LOAD_P(void, gen_ptr_004fb0e0);
  GT_STORE_P(*source_object, GT_LOAD_P(void, gen_ptr_004fb0e0));
  if (data_ptr == 0)
  {
    return;
  }
  callee_00265638(data_ptr);
  return;
}
