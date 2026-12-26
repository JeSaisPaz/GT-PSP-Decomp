/* GT PSP EBOOT 0x00091fbc - leaf helper */
#include "p2r9s_b02_00.h"
void p2r9s_p2r9s_b02_00_00091fbc(Arg0Object_2b0127 *object, u32 value2, u32 value3, u32 value4, u32 value5)
{
  s32 state;
  state = GT_LOAD_FN(Vcall_00091fbc_1, GT_LOAD_P(Vtable_00091fbc_object, object->ptr_0)->ptr_24)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5));
  if (state == 0)
  {
    return;
  }
  object->u8_a9 = 0;
  if (((s8) object->u8_a8) == '\0')
  {
    FUN_00090ec4(((void *) object) + 0x70);
    FUN_00090e8c(((void *) object) + 0x70, object->s32_ac);
    return;
  }
  FUN_00090e10(((u8 *) object) + 0x70);
  return;
}
