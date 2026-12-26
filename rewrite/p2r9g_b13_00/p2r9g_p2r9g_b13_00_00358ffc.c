/* GT PSP EBOOT 0x00358ffc - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_00358ffc(Arg0Object_707027 *object, Arg1Object_47a164 *value2, u32 value3)
{
  u32 result;
  LocalView_p2r9g_b13_00_00358ffc_ptr *object_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  s32 stride;
  u32 state;
  s32 amount;
  LocalView_p2r9g_b13_00_00358ffc_ptr2 *item_ptr;
  u32 adjustment;
  stride = value2->s32_8;
  object->u32_0 = value3;
  object->u32_4 = 0;
  object->u32_8 = stride;
  object->u32_c = 0;
  object->u32_10 = 0;
  result = FUN_0036061c(stride << 2);
  state = object->u32_8;
  object->u32_4 = result;
  if (state != 0)
  {
    adjustment = 0;
    stride = value2->s32_4;
    while (1)
    {
      stride = *((s32 *) ((__INTPTR_TYPE__) ((adjustment * 4) + stride)));
      *((s32 *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (adjustment * 4))) = stride;
      if (stride != 0)
      {
        thunk_FUN_0035c804(stride + 4, 1);
        state = object->u32_8;
      }
      adjustment = adjustment + 1;
      if (state <= adjustment)
        break;
      stride = value2->s32_4;
    }

  }
  result = FUN_0036061c(state << 2);
  state = object->u32_8;
  object->u32_c = result;
  if (state != 0)
  {
    adjustment = 0;
    stride = value2->s32_c;
    while (1)
    {
      stride = *((s32 *) ((__INTPTR_TYPE__) (stride + (adjustment * 4))));
      *((s32 *) (((u8 *) GT_LOAD_P(void, object->voidptr_c)) + (adjustment * 4))) = stride;
      if (stride != 0)
      {
        thunk_FUN_0035c804(stride + 4, 1);
        state = object->u32_8;
      }
      adjustment = adjustment + 1;
      if (state <= adjustment)
        break;
      stride = value2->s32_c;
    }

  }
  stride = FUN_0036061c(0x18);
  object->u32_10 = stride;
  offset = 0;
  do
  {
    object_ptr = (LocalView_p2r9g_b13_00_00358ffc_ptr *) ((__INTPTR_TYPE__) (offset + stride));
    offset = offset + 4;
    object_ptr->u32_0 = 0;
  }
  while (offset != 0x18);
  offset = 0;
  stride = value2->s32_10;
  while (1)
  {
    if ((*((s32 *) ((__INTPTR_TYPE__) (stride + offset)))) == 0)
    {
      return;
    }
    stride = FUN_00331f60(gt_ptr_from_u32(*((u32 *) ((__INTPTR_TYPE__) (stride + offset)))));
    delta = object->u32_10;
    result = FUN_0036061c(stride + 1);
    distance = object->u32_10;
    amount = value2->s32_10;
    *((u32 *) ((__INTPTR_TYPE__) (delta + offset))) = result;
    object_ptr = (LocalView_p2r9g_b13_00_00358ffc_ptr *) ((__INTPTR_TYPE__) (distance + offset));
    item_ptr = (LocalView_p2r9g_b13_00_00358ffc_ptr2 *) ((__INTPTR_TYPE__) (amount + offset));
    offset = offset + 4;
    FUN_00375a88(GT_LOAD_P(void, object_ptr->voidptr_0), GT_LOAD_P(u32, item_ptr->ptr_0), stride + 1);
    if (offset == 0x18)
      break;
    stride = value2->s32_10;
  }

  return;
}
