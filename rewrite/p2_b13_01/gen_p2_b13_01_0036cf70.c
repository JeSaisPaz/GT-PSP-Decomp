/* GT PSP EBOOT 0x0036cf70 - leaf helper */
#include "p2_b13_01.h"
Arg0Object_600614 *gen_p2_b13_01_0036cf70(Arg0Object_600614 *object, Arg1Object_9f7653 *object2, Arg0Object_600614 *object3)
{
  u32 offset;
  u32 delta;
  u32 distance;
  s32 stride;
  u32 amount;
  u32 adjustment;
  u32 increment;
  s32 shift;
  u32 size;
  distance = object->u32_0;
  if (distance < 2)
  {
    return object;
  }
  delta = object2->u32_0;
  if (delta < 2)
  {
    return (void *) object2;
  }
  if (distance == 4)
  {
    if (delta != 4)
    {
      return object;
    }
    if (object->u32_4 == object2->u32_4)
    {
      return object;
    }
    return (void *) gen_arru32_004926b0;
  }
  if (delta == 4)
  {
    return (void *) object2;
  }
  if (delta == 2)
  {
    if (distance == 2)
    {
      distance = object->u32_8;
      amount = object->u32_10;
      size = object->u32_14;
      delta = object->u32_c;
      object3->u32_4 = object->u32_4;
      object3->u32_0 = 2;
      object3->u32_8 = distance;
      object3->u32_c = delta;
      object3->u32_10 = amount;
      object3->u32_14 = size;
      object3->u32_4 = object->u32_4 & object2->u32_4;
      return object3;
    }
    return object;
  }
  if (distance == 2)
  {
    return (void *) object2;
  }
  distance = object->u32_8;
  size = object2->u32_8;
  amount = object->u32_10;
  delta = object->u32_14;
  shift = distance - size;
  if (shift < (-shift))
  {
    stride = -shift;
  }
  else
  {
    stride = shift;
  }
  adjustment = object2->u32_10;
  increment = object2->u32_14;
  if (stride < 0x40)
  {
    stride = 0;
    if (((s32) size) < ((s32) distance))
    {
      do
      {
        offset = increment << 0x1f;
        increment = increment >> 1;
        stride = stride + 1;
        adjustment = ((adjustment & 1) | offset) | (adjustment >> 1);
      }
      while (shift != stride);
      size = size + stride;
    }
    if (((s32) distance) < ((s32) size))
    {
      shift = 0;
      do
      {
        offset = delta << 0x1f;
        delta = delta >> 1;
        shift = shift + 1;
        amount = ((amount & 1) | offset) | (amount >> 1);
      }
      while ((size - distance) != shift);
      distance = distance + shift;
      goto label_1;
    }
    size = object->u32_4;
  }
  else
  {
    if (((s32) size) < ((s32) distance))
    {
      adjustment = 0;
      increment = 0;
    }
    else
    {
      amount = 0;
      delta = 0;
      distance = size;
    }
    label_1:
    size = object->u32_4;

  }
  offset = amount + adjustment;
  if (size == object2->u32_4)
  {
    delta = (((u32) (offset < amount)) + delta) + increment;
    object3->u32_4 = size;
    object3->u32_8 = distance;
    object3->u32_10 = offset;
    object3->u32_14 = delta;
  }
  else
  {
    offset = amount - adjustment;
    if (size == 0)
    {
      delta = (delta - increment) - ((u32) (amount < offset));
    }
    else
    {
      offset = adjustment - amount;
      delta = (increment - delta) - ((u32) (adjustment < offset));
    }
    if (((s32) delta) < 0)
    {
      object3->u32_4 = 1;
      object3->u32_8 = distance;
      object3->u32_10 = -offset;
      object3->u32_14 = (-((u32) ((-offset) != 0))) - delta;
    }
    else
    {
      object3->u32_8 = distance;
      object3->u32_10 = offset;
      object3->u32_14 = delta;
      object3->u32_4 = 0;
    }
    offset = object3->u32_10;
    delta = object3->u32_14;
    distance = ((u32) ((offset - 1) < offset)) + (delta - 1);
    if (distance < 0x10000000)
    {
      if (distance == 0xfffffff)
      {
        if ((offset - 1) == 0xffffffff)
          goto label_2;
        distance = object3->u32_8;
      }
      else
      {
        distance = object3->u32_8;
      }
      size = offset >> 0x1f;
      amount = offset;
      do
      {
        offset = amount * 2;
        delta = size | (delta << 1);
        increment = ((u32) ((offset - 1) < offset)) + (delta - 1);
        distance = distance - 1;
        object3->u32_10 = offset;
        object3->u32_14 = delta;
        object3->u32_8 = distance;
        if (0xfffffff < increment)
          break;
        size = (amount & 0x7fffffff) >> 0x1e;
        amount = offset;
      }
      while ((increment != 0xfffffff) || ((offset - 1) != 0xffffffff));
    }
  }
  label_2:
  object3->u32_0 = 3;

  if (0x1fffffff < delta)
  {
    object3->u32_10 = ((offset & 1) | (delta << 0x1f)) | (offset >> 1);
    object3->u32_14 = delta >> 1;
    object3->u32_8 = object3->u32_8 + 1;
  }
  return object3;
}
