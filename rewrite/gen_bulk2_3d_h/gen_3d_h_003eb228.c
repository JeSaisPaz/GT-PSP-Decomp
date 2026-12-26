/* GT PSP EBOOT 0x003eb228 - leaf helper */
#include "gen_bulk2_3d_h.h"

void gen_3d_h_003eb228(GenObj_3d_h_arg0_ca8c95 *object)
{
  GenFrame_003eb228 frame;
  s32 offset;
  u32 *handle;
  s32 offset2;
  s32 state;
  GT_STORE_P(object->f_0 , gen_tbl_004ca158);
  gen_callee_003eaa84(object->f_e4, object->f_e8, frame.f_1e);
  offset = object->f_e4;
  if (offset != 0)
  {
    gen_callee2_00257c54(offset, ((object->f_ec - offset) >> 2) << 2, 4);
  }
  gen_callee_003eaa84(object->f_cc, object->f_d0, &frame.f_1f);
  offset2 = object->f_cc;
  if (offset2 != 0)
  {
    gen_callee2_00257c54(offset2, ((object->f_d4 - offset2) >> 2) << 2, 4);
  }
  handle = ((void *) GT_LOAD_P(void, object->f_30)) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee3_0035c804(((void *) GT_LOAD_P(void, object->f_30)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, &frame.f_20);
  }
  gen_callee_00179548(object);
  gen_callee2_00360654(object);
  return;
}
