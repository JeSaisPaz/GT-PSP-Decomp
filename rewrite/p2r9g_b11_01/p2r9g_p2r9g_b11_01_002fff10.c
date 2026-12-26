/* GT PSP EBOOT 0x002fff10 - leaf helper */
#include "p2r9g_b11_01.h"
void p2r9g_p2r9g_b11_01_002fff10(float value, Arg1Object_ec911c *value2)
{
  LocalView_p2r9g_b11_01_002fff10_tmp *object_ptr;
  LocalView_p2r9g_b11_01_002fff10_ptr *item_ptr;
  object_ptr = 0;
  if ((-1) < value2->s16_98)
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fff10_ptr, value2->ptr_a0)->voidptr_0) + (value2->s16_98 * 6);
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fff10_ptr, value2->ptr_a0);
  while (1)
  {
    if (object_ptr == 0)
    {
      return;
    }
    if (((s16) object_ptr->u16_2) < 0)
    {
      object_ptr = (LocalView_p2r9g_b11_01_002fff10_tmp *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_4));
    }
    else
      if (((s32) (((u32) object_ptr->u16_2) << 0x11)) < 0)
    {
      object_ptr = (LocalView_p2r9g_b11_01_002fff10_tmp *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_4));
    }
    else
    {
      FUN_00303f6c(value, ((void *) value2) + 0xc8, value2, object_ptr);
      object_ptr = (LocalView_p2r9g_b11_01_002fff10_tmp *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_4));
    }
    if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
      break;
    object_ptr = (LocalView_p2r9g_b11_01_002fff10_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fff10_tmp, item_ptr->ptr_0)) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 6));
  }

  return;
}
