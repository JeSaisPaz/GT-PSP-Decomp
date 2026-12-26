/* GT PSP EBOOT 0x0029a190 - leaf helper */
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

u64 r5_up54_0029a190(GenObj_up54_arg0_43003a *source)
{
  u8 *p = (u8 *) GT_LOAD_P(void, source->f_24_ptr3);
  u64 *data_ptr;
  p += (8u - gt_ptr_misalign(p, 8u)) & 7u;
  data_ptr = (u64 *) p;
  GT_STORE_P(source->f_24_ptr3 , (void *) (p + 8));
  return *data_ptr;
}
