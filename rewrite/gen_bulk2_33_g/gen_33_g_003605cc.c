/* GT PSP EBOOT 0x003605cc - leaf helper */
#include "gen_bulk2_33_g.h"

u8 *gen_33_g_003605cc(void)
{
  u8 *handle;
  u8 *handle2;
  handle2 = GT_LOAD_P(void, gen_ptr_004dce08);
  gen_callee_003605b4(handle2);
  handle = GT_LOAD_P(void, gen_ptr_004dce54);
  GT_STORE_P(gen_ptr_004dce54 , handle2);
  return handle;
}
