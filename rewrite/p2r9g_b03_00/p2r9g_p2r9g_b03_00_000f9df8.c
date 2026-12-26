/* GT PSP EBOOT 0x000f9df8 - leaf helper */
#include "p2r9g_b03_00.h"
void p2r9g_p2r9g_b03_00_000f9df8(Arg0Object_93875b *object)
{
  u8 word;
  u32 value;
  u32 offset;
  u32 delta;
  u32 *aux_ptr;
  s32 distance;
  s32 stride;
  u32 amount;
  value = object->u32_0;
  if (((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18)) == 0x47636966)
  {
    value = object->u32_4;
    offset = object->u32_14;
    amount = 0;
    stride = ((s32) ((__INTPTR_TYPE__) object)) - ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18));
    value = ((((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18)) + stride;
    object->u32_4 = (((((s32) ((__INTPTR_TYPE__) object)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object)) >> 0x18);
    object->u32_14 = (((value * 0x1000000) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
    while (1)
    {
      value = object->u32_10;
      distance = amount * 4;
      word = ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18)) <= amount;
      amount = amount + 1;
      if (word)
        break;
      delta = object->u32_14;
      aux_ptr = (u32 *) ((__INTPTR_TYPE__) (distance + ((((delta << 0x18) | (((delta >> 8) & 0xff) << 0x10)) | (((delta >> 0x10) & 0xff) << 8)) | (delta >> 0x18))));
      value = *aux_ptr;
      offset = (((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
      value = stride + offset;
      if (offset != 0)
      {
        *aux_ptr = (((value * 0x1000000) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
        delta = object->u32_14;
      }
      value = *((u32 *) ((__INTPTR_TYPE__) (distance + ((((delta << 0x18) | (((delta >> 8) & 0xff) << 0x10)) | (((delta >> 0x10) & 0xff) << 8)) | (delta >> 0x18)))));
      FUN_000f99f0((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18), stride);
    }

    value = object->u32_1c;
    amount = object->u32_18;
    offset = 0;
    value = stride + ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18));
    object->u32_1c = (((value * 0x1000000) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
    while (1)
    {
      word = ((((amount << 0x18) | (((amount >> 8) & 0xff) << 0x10)) | (((amount >> 0x10) & 0xff) << 8)) | (amount >> 0x18)) <= offset;
      distance = offset * 4;
      offset = offset + 1;
      if (word)
        break;
      value = object->u32_1c;
      aux_ptr = (u32 *) ((__INTPTR_TYPE__) (distance + ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18))));
      value = *aux_ptr;
      delta = (((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
      value = stride + delta;
      if (delta != 0)
      {
        *aux_ptr = (((value * 0x1000000) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
        amount = object->u32_18;
      }
    }

    value = object->u32_24;
    offset = 0;
    value = stride + ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18));
    object->u32_24 = (((value * 0x1000000) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
    value = object->u32_18;
    while (1)
    {
      word = ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18)) <= offset;
      distance = offset * 4;
      offset = offset + 1;
      if (word)
        break;
      amount = object->u32_24;
      aux_ptr = (u32 *) ((__INTPTR_TYPE__) (distance + ((((amount << 0x18) | (((amount >> 8) & 0xff) << 0x10)) | (((amount >> 0x10) & 0xff) << 8)) | (amount >> 0x18))));
      amount = *aux_ptr;
      delta = (((amount << 0x18) | (((amount >> 8) & 0xff) << 0x10)) | (((amount >> 0x10) & 0xff) << 8)) | (amount >> 0x18);
      amount = stride + delta;
      if (delta != 0)
      {
        *aux_ptr = (((amount * 0x1000000) | (((amount >> 8) & 0xff) << 0x10)) | (((amount >> 0x10) & 0xff) << 8)) | (amount >> 0x18);
        value = object->u32_18;
      }
    }

  }
  return;
}
