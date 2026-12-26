/* GT PSP EBOOT 0x00099610 - leaf helper */
#include "gen_sg2_b5.h"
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

void gen_sg2_b5_00099610(GenObj_sg2_b5_arg0_7d5e09 *value)
{
  s32 offset;
  void *handle;
  u8 *cursor;
  offset = value->f_4_s32;
  GT_STORE_P(value->f_4_ptr3 , (void *) value);
  cursor = (u8 *) (((u8 *) ((void *) value)) - offset);
  handle = cursor + value->f_10;
  if (value->f_10 != 0)
  {
    GT_STORE_P(value->f_10_ptr2 , handle);
    gen_callee_a75212_00099338(handle, cursor, 0);
  }
  if (value->f_14 != 0)
  {
    GT_STORE_P(value->f_14_ptr1 , cursor + value->f_14);
  }
  return;
}
