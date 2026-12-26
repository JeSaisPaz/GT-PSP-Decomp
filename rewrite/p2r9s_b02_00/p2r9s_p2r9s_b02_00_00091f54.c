/* GT PSP EBOOT 0x00091f54 - leaf helper */
#include "p2r9s_b02_00.h"
void p2r9s_p2r9s_b02_00_00091f54(Arg0Object_92b6a0 *object, u32 value2, u32 value3, u32 value4, float fvalue5)
{
  s32 state;
  state = GT_LOAD_FN(Vcall_00091f54_1, GT_LOAD_P(Vtable_00091f54_object, object->ptr_0)->ptr_24)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, fvalue5);
  if (state != 0)
  {
    if (((s8) object->u8_a8) == '\0')
    {
      FUN_00091bfc(((void *) object) + 0x70);
    }
    else
    {
      FUN_00090e24(((void *) object) + 0x70);
    }
    object->s32_b0 = 0;
    object->u8_a9 = 1;
    object->s32_ac = 0;
  }
  return;
}
