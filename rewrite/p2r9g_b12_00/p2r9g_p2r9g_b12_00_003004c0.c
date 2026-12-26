/* GT PSP EBOOT 0x003004c0 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_003004c0(float value, Arg1Object_bbaf8b *value2)
{
  s16 state;
  u16 word;
  LocalView_p2r9g_b12_00_003004c0_tmp *object_ptr;
  s32 status;
  LocalView_p2r9g_b12_00_003004c0_ptr *item_ptr;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003004c0_ptr, value2->ptr_24);
  status = (s32) value2->s16_1c;
  object_ptr = 0;
  if ((-1) < status)
  {
    object_ptr = (LocalView_p2r9g_b12_00_003004c0_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003004c0_tmp, item_ptr->ptr_0)) + (status * 0xf0));
  }
  if (object_ptr != 0)
  {
    do
    {
      word = object_ptr->u16_e2;
      if ((((word & 4) == 0) && ((word & 0x80) == 0)) && ((word & 0x100) == 0))
      {
        FUN_002fb62c(value, object_ptr, ((void *) value2) + 0xb4);
      }
    }
    while (((-1) < object_ptr->s16_e8) && ((object_ptr = (LocalView_p2r9g_b12_00_003004c0_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003004c0_tmp, item_ptr->ptr_0)) + (object_ptr->s16_e8 * 0xf0)), object_ptr != 0)));
  }
  FUN_00300000(value2);
  FUN_002fff10(value, value2);
  object_ptr = (LocalView_p2r9g_b12_00_003004c0_tmp *) ((__INTPTR_TYPE__) ((s32) value2->s16_1c));
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003004c0_ptr, value2->ptr_24);
  if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
  {
    object_ptr = 0;
  }
  else
  {
    object_ptr = (LocalView_p2r9g_b12_00_003004c0_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003004c0_tmp, item_ptr->ptr_0)) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 0xf0));
  }
  if (object_ptr != 0)
  {
    do
    {
      if ((object_ptr->u16_e2 & 4) == 0)
      {
        if ((object_ptr->u16_e2 & 0x80) == 0)
        {
          FUN_002fc220(object_ptr, value);
          if (GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003004c0_1, value2->ptr_38) != GT_LOAD_P(void, value2->voidptr_3c))
          {
            FUN_002f9748(object_ptr, GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003004c0_1, value2->ptr_38)->voidptr_0));
          }
        }
        state = object_ptr->s16_e8;
      }
      else
      {
        state = object_ptr->s16_e8;
      }
    }
    while (((-1) < state) && ((object_ptr = (LocalView_p2r9g_b12_00_003004c0_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003004c0_tmp, item_ptr->ptr_0)) + (state * 0xf0)), object_ptr != 0)));
  }
  return;
}
