/* GT PSP EBOOT 0x0031a14c - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0031a14c(Arg0Object_5d4ba0 *object)
{
  s32 state;
  s32 status;
  state = FUN_0031a048(object->s32_c);
  status = state;   /* a1 = v0 in the bnez delay slot: slot 8 gets the nonzero state */
  if ((state == 0) && ((gen_u8_00564ae0 != '\0') || ((status = GT_LOAD_FN(Vcall_0031a14c_1, GT_LOAD_P(Vtable_0031a14c_object, object->ptr_0)->ptr_c)(object, 0), status == 0))))
  {
    return;
  }
  GT_LOAD_FN(Vcall_0031a14c_2, GT_LOAD_P(Vtable_0031a14c_object, object->ptr_0)->ptr_8)(object, status);
  return;
}
