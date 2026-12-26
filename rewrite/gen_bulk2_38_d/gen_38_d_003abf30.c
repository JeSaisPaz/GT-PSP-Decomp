/* GT PSP EBOOT 0x003abf30 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003abf30(GenObj_38_d_arg0_9eba0d *object)
{
  u8 *handle;
  handle = GT_LOAD_P(void, object->f_0);
  if (handle != gen_arru8_005712a4)
  {
    if (0 < (*((s32 *) (((void *) handle) + (-4)))))
    {
      gen_callee_003903a0(object, 0, 0, 0);
      handle = GT_LOAD_P(void, object->f_0);
    }
    *((u32 *) (((void *) handle) + (-4))) = 0xffffffff;
  }
  return;
}
