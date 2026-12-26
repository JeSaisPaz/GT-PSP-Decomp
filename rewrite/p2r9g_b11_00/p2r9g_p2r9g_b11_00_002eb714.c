/* GT PSP EBOOT 0x002eb714 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002eb714(Arg0Object_743a79 *value, s32 value2, Arg2Object_6b5839 *object3)
{
  s32 state;
  LocalView_p2r9g_b11_00_002eb714_ptr *object_ptr;
  u32 result;
  if (value2 == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002eb714_ptr, object3->ptr_48);
    if (object_ptr->s32_0 == 1)
    {
      result = 0xffffffff;
      if ((-1) < ((s32) object3->u32_38))
      {
        result = object3->u32_40;
      }
      state = FUN_002e998c(object3->u32_0, object3->u32_24, object3->u32_20, object_ptr->s32_8 + object3->u32_2c, object3->u32_28, result);
      label_1:
      value->s32_1c = state;

      if (state < 0)
      {
        return;
      }
    }
    else
      if (object_ptr->s32_0 == 2)
    {
      result = 0xffffffff;
      if ((-1) < ((s32) object3->u32_38))
      {
        result = object3->u32_40;
      }
      state = FUN_002e99d0(object3->u32_0, object3->u32_24, object3->u32_20, object_ptr->s32_8, object_ptr->s32_4 + object3->u32_2c, object3->u32_28, result, object3->u32_4c);
      goto label_1;
    }
    value->u8_4 = value->u8_4 & 0xed;
    goto label_2;
  }
  if (value->s32_1c < 0)
    goto label_2;
  switch (value2)
  {
    case 2:

    case 3:
      FUN_002e9ac4(value->u32_1c);
      value->u32_1c = 0xffffffff;

    case 0:

    case 1:
      label_2:
    break;


    case 4:
      FUN_002eb1d0(value, object3);
      break;

    case 5:
      *((s16 *) (((u8 *) gen_arrs16_0053def4) + (value->s32_1c * 2))) = (s16) ((__INTPTR_TYPE__) object3);
      fn_str_setpitch_002e9bf8(value->u32_1c, object3);
      break;

    case 6:
      FUN_002e9c44(value->u32_1c, object3);

  }

  return;
}
/* gt-local-literal: compiler-generated switch jump table */
