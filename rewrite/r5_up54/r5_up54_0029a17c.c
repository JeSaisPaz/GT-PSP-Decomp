/* GT PSP EBOOT 0x0029a17c - leaf helper */
#include "r5_up54.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up54_0029a17c(GenObj_up54_arg0_d8bf38 *source)
{
  u32 *data_ptr;
  data_ptr = (void *) GT_LOAD_P(void, source->f_24_ptr1);
  GT_STORE_P(source->f_24_ptr2 , (void *) ((void *) (((u8 *) data_ptr) + 4)));
  return *data_ptr;
}
