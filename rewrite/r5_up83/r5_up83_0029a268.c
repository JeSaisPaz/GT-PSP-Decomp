/* GT PSP EBOOT 0x0029a268 - leaf helper */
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

void *r5_up83_0029a268(void *source, GenObj_up83_arg1_89c679 *input)
{
  GenFrame_0029a268 frame;
  u32 *data_ptr;
  data_ptr = GT_LOAD_P(void, input->f_24_ptr1);
  GT_STORE_P(input->f_24 , (u32 *) (((u8 *) data_ptr) + 4));
  callee_71c6bd_00381eb8(source, *data_ptr, frame.f_20);
  return source;
}
