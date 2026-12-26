/* GT PSP EBOOT 0x00384ff8 - leaf helper */
#include "gen_bulk2_33_o.h"

void gen_33_o_00384ff8(GenVtObj_33_o_004b8be8 *object)
{
  u8 *handle;
  handle = GT_LOAD_P(void, object->f_0);
  if (handle != gen_arru8_00570fdc)
  {
    if (0 < (*((s32 *) (((void *) handle) + (-4)))))
    {
      gen_callee_0038234c(object, 0, 0, 0);
      handle = GT_LOAD_P(void, object->f_0);
    }
    *((u32 *) (((void *) handle) + (-4))) = 0xffffffff;
  }
  return;
}
