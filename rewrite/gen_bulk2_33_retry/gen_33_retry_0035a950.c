/* GT PSP EBOOT 0x0035a950 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_0035a950(GenVtObj_33_retry_004d6e40 *object)
{
  GenFrame_0035a950 frame;
  s32 state;
  u32 *handle;
  handle = ((void *) GT_LOAD_P(void, object->f_4)) + (-0xc);
  GT_STORE_P(object->f_0 , gen_tbl_004d6ee0);
  if ((handle != gen_arru32_00573498) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(void, object->f_4)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_7dd099_00470884(handle, frame.f_20);
  }
  gen_callee_03d48c_003600f4(object);
  gen_callee_b738e8_00360654(object);
  return;
}
