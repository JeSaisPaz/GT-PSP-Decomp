/* GT PSP EBOOT 0x0024d0b4 - leaf helper */
#include "p2r9g_b09_00.h"
s32 p2r9g_p2r9g_b09_00_0024d0b4(Arg0Object_694a00 *value, Arg1Object_12d7f1 *object2)
{
  u8 word;
  u16 state;
  void *aux_ptr;
  u32 offset;
  s32 delta;
  s32 distance;
  s32 status;
  offset = (u32) value->u16_1c;
  delta = value->s32_20;
  status = (delta + offset) + (-1);
  if (((s32) offset) <= status)
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) (((u32) status) - offset));
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) status);
  }
  distance = delta;
  while (1)
  {
    state = *((u16 *) (((u8 *) GT_LOAD_P(void, value->voidptr_10)) + (distance * 2)));
    if (state == object2->u16_0)
    {
      return value->s32_c + (distance * ((u32) value->u16_1e));
    }
    if ((state == 0) || (((u32) ((__UINTPTR_TYPE__) aux_ptr)) == ((u32) distance)))
      break;
    word = distance == (offset - 1);
    distance = distance + 1;
    if (word)
    {
      distance = 0;
    }
  }

  if (delta == 0)
  {
    value->u32_20 = offset - 1;
  }
  else
  {
    value->s32_20 = delta + (-1);
  }
  aux_ptr = ((u8 *) GT_LOAD_P(void, value->voidptr_c)) + ((s32) (value->s32_20 * ((u32) value->u16_1e)));
  FUN_00332018(aux_ptr, 0, (u32) value->u16_1e);
  *((s16 *) (((u8 *) GT_LOAD_P(void, value->voidptr_10)) + (value->s32_20 * 2))) = object2->u16_0;
  *((s8 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, value->voidptr_28)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, value->voidptr_20)))))) = ((s8) object2->s16_4) << 1;
  value->u8_5d = 1;
  return (s32) ((__INTPTR_TYPE__) aux_ptr);
}
