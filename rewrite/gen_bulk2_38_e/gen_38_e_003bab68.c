/* GT PSP EBOOT 0x003bab68 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bab68(u32 value, GenObj_38_e_arg1_f56df3 *object2)
{
  GenFrame_003bab68 frame;
  s32 offset;
  u32 *handle;
  (void) value;
  offset = object2->f_4;
  object2->f_4 = offset + (-1);
  if ((offset + (-1)) == (-1))
  {
    handle = ((void *) GT_LOAD_P(void, object2->f_0)) + (-0xc);
    if ((handle != gen_arru32_00571298) && ((offset = gen_callee2_0035c804(((void *) GT_LOAD_P(void, object2->f_0)) + (-4), 0xffffffff), offset < 1)))
    {
      gen_callee_0038f554(handle, frame.f_20);
    }
    gen_callee_00360654(object2);
  }
  return;
}
