/* GT PSP EBOOT 0x0020e56c - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020e56c(Arg0Object_f1fcb1 *object)
{
  s32 state;
  state = GT_LOAD_FN(Vcall_0020e56c_1, GT_LOAD_P(Vtable_0020e56c_object, object->ptr_0)->ptr_20)(object);
  if (state != 0)
  {
    object->s32_20 = 0;
    FUN_002f35a0(state);
    if (((s8) object->u8_24) != '\0')
    {
      FUN_a7cb_00331254(state);
      object->u8_24 = 0;
    }
  }
  return;
}
