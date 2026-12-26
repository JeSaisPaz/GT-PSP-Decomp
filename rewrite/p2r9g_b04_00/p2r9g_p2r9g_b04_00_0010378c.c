/* GT PSP EBOOT 0x0010378c - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_0010378c(Arg0Object_accd90 *object)
{
  u8 word;
  u32 value;
  u32 offset;
  s32 delta;
  u32 distance;
  s32 stride;
  value = object->u32_0;
  if (((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18)) == 0x4743616d)
  {
    value = object->u32_4;
    offset = object->u32_14;
    distance = 0;
    stride = ((s32) ((__INTPTR_TYPE__) object)) - ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18));
    value = ((((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18)) + stride;
    object->u32_4 = (((((s32) ((__INTPTR_TYPE__) object)) << 0x18) | (((((u32) ((__UINTPTR_TYPE__) object)) >> 8) & 0xff) << 0x10)) | (((((u32) ((__UINTPTR_TYPE__) object)) >> 0x10) & 0xff) << 8)) | (((u32) ((__UINTPTR_TYPE__) object)) >> 0x18);
    object->u32_14 = (((value * 0x1000000) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
    while (1)
    {
      value = object->u32_10;
      delta = distance * 0x20;
      word = ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18)) <= distance;
      distance = distance + 1;
      if (word)
        break;
      value = object->u32_14;
      FUN_00103634(delta + ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18)), stride);
    }

    value = object->u32_1c;
    offset = 0;
    value = stride + ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18));
    object->u32_1c = (((value * 0x1000000) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
    while (1)
    {
      value = object->u32_18;
      delta = offset * 0x20;
      word = ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18)) <= offset;
      offset = offset + 1;
      if (word)
        break;
      value = object->u32_1c;
      FUN_00103634(delta + ((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18)), stride);
    }

  }
  return;
}
