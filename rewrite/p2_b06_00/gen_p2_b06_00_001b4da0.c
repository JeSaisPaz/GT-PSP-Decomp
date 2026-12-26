/* GT PSP EBOOT 0x001b4da0 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b4da0(Arg0Object_2111a3 *value, s32 value2, Arg2Object_07eb58 *value3, u32 value4)
{
  FUN_1eba_00257a28(value3);
  if (value3->s32_48 != 0)
  {
    FUN_cab6_001b4bb4(value3->s32_48, value2, value3);
  }
  if (value2 != 0)
  {
    FUN_6c6e_001b66cc(value3, value);
    FUN_001b6a60(value3, value2);
    FUN_8cdc_001b66cc(value3, 0);
  }
  FUN_001b4c6c(value, value3, value4);
  GT_LOAD_FN(Vcall_001b4da0_1, GT_LOAD_P(Vtable_001b4da0_obj1, ((LocalView_p2_b06_00_001b4da0_obj1 *) GT_LOAD_P(void, value->voidptr_4))->ptr_0)->ptr_190)(GT_LOAD_P(void, value->voidptr_4), value3);
  return FUN_00257970(value3);
}
