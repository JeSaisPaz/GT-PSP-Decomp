/* GT PSP EBOOT 0x00327fdc - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_00327fdc(Arg0Object_7a9f1b *value, s32 value2)
{
  u32 offset;
  void *aux_ptr;
  LocalView_p2r9g_b12_00_00327fdc_ptr *object_ptr;
  s32 delta;
  u32 distance;
  u32 result;
  result = 0;
  offset = (value2 + 3U) & 0xfffffffc;
  FUN_003304e0(value);
  distance = offset + 0xc;
  if (distance <= value->u32_34)
  {
    value->u32_34 = value->u32_34 - distance;
    aux_ptr = (void *) FUN_91c7_00327a24(value);
    if (((s32) (((u32) ((__UINTPTR_TYPE__) aux_ptr)))) < 8)
    {
      FUN_00327c5c(value);
      aux_ptr = (void *) FUN_91c7_00327a24(value);
      if (((s32) (((u32) ((__UINTPTR_TYPE__) aux_ptr)))) < 8)
      {
        value->u32_34 = distance + value->s32_34;
        FUN_0033057c(value);
        return 0;
      }
    }
    object_ptr = (void *) FUN_00327a7c(value);
    result = object_ptr->u32_0;
    aux_ptr = (void *) FUN_00327e68(value, offset);
    if (aux_ptr == 0)
    {
      FUN_00327c5c(value);
      delta = value->s32_44;
      aux_ptr = (void *) FUN_003279bc(value, result);
      object_ptr = (LocalView_p2r9g_b12_00_00327fdc_ptr *) ((__INTPTR_TYPE__) (delta + (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 8)));
      aux_ptr = (void *) FUN_00327e68(value, offset);
      if (aux_ptr == 0)
      {
        FUN_00327a34(value, object_ptr);
        value->u32_34 = distance + value->s32_34;
        FUN_0033057c(value);
        return 0;
      }
    }
    GT_STORE_P(object_ptr->ptr_4 , (void *) aux_ptr);
  }
  FUN_0033057c(value);
  return result;
}
