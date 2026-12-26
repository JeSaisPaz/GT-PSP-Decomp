/* GT PSP EBOOT 0x00071330 - leaf helper */
#include "gen_sg2_b3.h"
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

GT_PTR32(u8) *fn_str_clearallmodel_00071330(u32 value, void *value2)
{
  s32 state;
  u8 *handle;
  GT_PTR32(u8) *handle2;
  GT_PTR32(u8) *handle3;
  (void) value;
  if (GT_LOAD_P(void, gen_ptr_004851f0) != 0)
  {
    handle2 = gen_tbl_00485204;
    handle3 = gen_tbl_004851f0;
    handle = GT_LOAD_P(void, gen_ptr_004851f0);
    do
    {
      state = gen_callee_02250e_003778c4(handle, value2);
      if (state == 0)
      {
        return handle3;
      }
      handle = GT_LOAD_P(u8, *handle2);
      handle3 = (GT_PTR32(u8) *) (((u8 *) handle3) + 20);
      handle2 = (GT_PTR32(u8) *) (((u8 *) handle2) + 20);
    }
    while (handle != 0);
  }
  return 0;
}
