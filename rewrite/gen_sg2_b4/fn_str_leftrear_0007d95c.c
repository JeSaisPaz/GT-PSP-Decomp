/* GT PSP EBOOT 0x0007d95c - leaf helper */
#include "gen_sg2_b4.h"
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

u32 fn_str_leftrear_0007d95c(u32 value)
{
  s32 state;
  u8 *handle = GT_LOAD_P(void, gen_ptr_004858d0);
  GT_PTR32(u8) *handle2;
  u32 *handle3;
  if (GT_LOAD_P(void, gen_ptr_004858d0) != 0)
  {
    handle2 = gen_tbl_004858d8;
    handle3 = (u32 *) (((u8 *) gen_tbl_004858d8) - 4);
    do
    {
      state = gen_callee_87b47d_003778c4(value, handle);
      if (state == 0)
      {
        return *handle3;
      }
      handle = GT_LOAD_P(u8, *handle2);
      handle3 = (u32 *) (((u8 *) handle3) + 8);
      handle2 = (GT_PTR32(u8) *) (((u8 *) handle2) + 8);
    }
    while (handle != 0);
  }
  return 0xffffffff;
}
