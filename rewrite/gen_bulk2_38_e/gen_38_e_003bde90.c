/* GT PSP EBOOT 0x003bde90 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bde90(GenObj_38_e_arg0_800a7c *object)
{
  GenFrame_003bde90 frame;
  void *handle;
  handle = GT_LOAD_P(void, object->f_4);
  GT_STORE_P(object->f_0 , gen_tbl_004c1270);
  if (handle != 0)
  {
    gen_callee_0038fcd8(frame.f_1c, object->f_8, frame.f_1f);
    gen_callee_003bdcb4(handle, frame.f_1c);
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00571298) && ((handle = gen_callee3_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), handle < ((void *) 1))))
    {
      gen_callee_0038f554(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
    }
  }
  GT_STORE_P(object->f_0 , gen_tbl_004c1288);
  gen_callee_00360654(object);
  return;
}
