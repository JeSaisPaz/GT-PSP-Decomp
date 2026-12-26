/* GT PSP EBOOT 0x0020f784 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020f784(Arg0Object_547249 *value, Arg1Object_2111a3 *value2)
{
  void *aux_ptr;
  aux_ptr = ((void *) value) + 0x10;
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, value2->voidptr_4)) + (-0xc)))) == 0)
  {
    return;
  }
  FUN_00330888(aux_ptr);
  FUN_0020f71c(value);
  value->u8_1fa = 0;
  value->u32_1c0 = 0;
  value->u32_1c4 = 0;
  value->u8_1fb = 0;
  value->u32_1fc = 0;
  value->u8_780 = 0;
  value->u8_781 = 0;
  FUN_00215ae4(((void *) value) + 0x140, value2);
  if (value->s32_58 == 0)
  {
    FUN_0020ee88(value);
  }
  FUN_00324be8(aux_ptr);
  FUN_b73d_00330b24(aux_ptr);
  return;
}
