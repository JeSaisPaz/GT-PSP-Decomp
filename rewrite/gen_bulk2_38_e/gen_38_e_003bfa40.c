/* GT PSP EBOOT 0x003bfa40 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bfa40(GenObj_38_e_arg0_5e4e02 *object)
{
  GenFrame_003bfa40 frame;
  s32 state;
  u32 *handle;
  handle = ((void *) GT_LOAD_P(void, object->f_4)) + (-0xc);
  GT_STORE_P(object->f_0 , gen_tbl_004c0f50);
  if ((handle != gen_arru32_00573498) && ((state = gen_callee2_0035c804(((void *) GT_LOAD_P(void, object->f_4)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_00470884(handle, frame.f_20);
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bbf70);
  gen_callee_00360654(object);
  return;
}
