/* GT PSP EBOOT 0x0008fb0c - leaf helper */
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

s32 gen_sg2_b5_0008fb0c(u32 value, void *value2)
{
  s32 state;
  u8 *handle;
  GT_PTR32(u8) *handle2;
  s32 offset;
  (void) value;
  offset = 0;
  handle2 = gen_tbl_004d9054;
  handle = GT_LOAD_P(void, gen_ptr_004d9054);
  while (1)
  {
    handle2 = (GT_PTR32(u8) *) (((u8 *) handle2) + 4);
    state = gen_callee_83afe4_00331fd8(value2, handle);
    if (state == 0)
    {
      return offset;
    }
    offset = offset + 1;
    if (offset == 10)
      break;
    handle = GT_LOAD_P(u8, *handle2);
  }

  return -1;
}
