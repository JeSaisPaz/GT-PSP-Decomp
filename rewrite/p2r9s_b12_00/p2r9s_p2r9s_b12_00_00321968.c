/* GT PSP EBOOT 0x00321968 - leaf helper */
#include "p2r9s_b12_00.h"
u32 p2r9s_p2r9s_b12_00_00321968(Arg0Object_20d46d *object)
{
  Frame_00321968 frame;
  u8 word;
  u16 value;
  s32 offset;
  LocalView_p2r9s_b12_00_00321968_ptr *object_ptr;
  u8 *cursor;
  u8 *scan_ptr;
  s32 data_word;
  u32 delta;
  u32 distance;
  u8 *aux_ptr;
  u32 stride;
  u32 amount;
  u32 adjustment;
  u16 *walk_ptr;
  u32 increment;
  u8 *offset_ptr;
  s32 shift;
  u16 *temp_ptr;
  s32 field_value;
  u8 *call_ptr;
  u16 raw_word;
  u32 size;
  void *position_ptr;
  u8 *range_ptr;
  s32 byte_offset;
  u32 element_count;
  void *limit_ptr;
  void *next_ptr;
  u16 bits;
  u16 state;
  size = 0;
  stride = (u32) ((s16) object->s32_20);
  object->u16_22 = 0;
  adjustment = object->s32_4;
  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
  shift = object->s32_10;
  offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
  if (((s32) stride) < 0)
  {
    stride = stride + 0x10;
    if (walk_ptr == temp_ptr)
    {
      object->s16_20 = (s16) stride;
      GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
      GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
      adjustment = object->s32_4;
      walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
      temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
      shift = object->s32_10;
      offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
      call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
      stride = (u32) ((s16) object->s32_20);
      size = (u32) object->u16_22;
    }
    bits = *walk_ptr;
    walk_ptr = (u16 *) (((u8 *) walk_ptr) + 2);
    adjustment = adjustment | (((u32) bits) << (stride & 0x1f));
  }
  delta = adjustment >> 1;
  if (((s8) object->u8_28) != '\0')
  {
    distance = adjustment >> 0x10;
    element_count = adjustment & 0xffff;
    delta = stride - 0x10;
    if (((s32) (stride - 0x10)) < 0)
    {
      if (walk_ptr == temp_ptr)
      {
        object->s32_4 = distance;
        GT_STORE_P(object->ptr_c , (void *) temp_ptr);
        GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
        GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
        object->u16_22 = (s16) size;
        GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
        object->s16_20 = (s16) stride;
        GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
        distance = object->s32_4;
        walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
        temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
        shift = object->s32_10;
        offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
        call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
        stride = (u32) ((s16) object->s32_20);
        size = (u32) object->u16_22;
      }
      bits = *walk_ptr;
      walk_ptr = (u16 *) (((u8 *) walk_ptr) + 2);
      distance = distance | (((u32) bits) << (stride & 0x1f));
      delta = stride;
    }
    stride = delta - 0x10;
    if (element_count == 0x8b1f)
    {
      stride = delta - 8;
      element_count = distance >> 8;
      if (((s32) stride) < 0)
      {
        stride = delta + 8;
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = element_count;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->s16_20 = (s16) stride;
          object->u16_22 = (s16) size;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          element_count = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          shift = object->s32_10;
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          stride = (u32) ((s16) object->s32_20);
          size = (u32) object->u16_22;
        }
        bits = *walk_ptr;
        walk_ptr = (u16 *) (((u8 *) walk_ptr) + 2);
        element_count = element_count | (((u32) bits) << (stride & 0x1f));
      }
      if ((distance & 0xff) != 8)
      {
        return 0;
      }
      delta = stride - 8;
      adjustment = element_count >> 8;
      if (((s32) delta) < 0)
      {
        delta = stride + 8;
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = adjustment;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->s16_20 = (s16) delta;
          object->u16_22 = (s16) size;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          adjustment = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          shift = object->s32_10;
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          delta = (u32) ((s16) object->s32_20);
          size = (u32) object->u16_22;
        }
        bits = *walk_ptr;
        walk_ptr = (u16 *) (((u8 *) walk_ptr) + 2);
        adjustment = adjustment | (((u32) bits) << (delta & 0x1f));
      }
      position_ptr = (void *) ((__INTPTR_TYPE__) 6);
      while (1)
      {
        position_ptr = ((u8 *) position_ptr) + (-1);
        if (position_ptr == ((void *) ((__INTPTR_TYPE__) (-1))))
          break;
        adjustment = adjustment >> 8;
        if (((s32) (delta - 8)) < 0)
        {
          delta = delta + 8;
          if (walk_ptr == temp_ptr)
          {
            object->s32_4 = adjustment;
            GT_STORE_P(object->ptr_c , (void *) temp_ptr);
            GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
            GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
            object->s16_20 = (s16) delta;
            object->u16_22 = (s16) size;
            GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
            GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
            temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
            shift = object->s32_10;
            offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
            call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
            size = (u32) object->u16_22;
            walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
            adjustment = object->s32_4;
            delta = (u32) ((s16) object->s32_20);
          }
          bits = *walk_ptr;
          walk_ptr = (u16 *) (((u8 *) walk_ptr) + 2);
          adjustment = adjustment | (((u32) bits) << (delta & 0x1f));
        }
        else
        {
          delta = delta - 8;
        }
      }

      distance = adjustment & 0xffff;
      stride = 0;
      if ((element_count & 4) != 0)
      {
        while (distance != stride)
        {
          stride = stride + 1;
          adjustment = adjustment >> 8;
          increment = delta - 8;
          if (((s32) (delta - 8)) < 0)
          {
            increment = delta + 8;
            if (walk_ptr == temp_ptr)
            {
              object->s32_4 = adjustment;
              GT_STORE_P(object->ptr_c , (void *) temp_ptr);
              GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
              GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
              object->s16_20 = (s16) increment;
              object->u16_22 = (s16) size;
              GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
              GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
              temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
              shift = object->s32_10;
              offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
              call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
              size = (u32) object->u16_22;
              walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
              increment = (u32) ((s16) object->s32_20);
              adjustment = object->s32_4;
            }
            bits = *walk_ptr;
            walk_ptr = (u16 *) (((u8 *) walk_ptr) + 2);
            adjustment = adjustment | (((u32) bits) << (increment & 0x1f));
          }
          delta = increment;
        }

      }
      stride = element_count & 8;
      while (distance = delta, stride != 0)
      {
        stride = adjustment & 0xff;
        adjustment = adjustment >> 8;
        delta = distance - 8;
        if (((s32) (distance - 8)) < 0)
        {
          delta = distance + 8;
          if (walk_ptr == temp_ptr)
          {
            object->s32_4 = adjustment;
            GT_STORE_P(object->ptr_c , (void *) temp_ptr);
            GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
            GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
            object->s16_20 = (s16) delta;
            object->u16_22 = (s16) size;
            GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
            GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
            walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
            delta = (u32) ((s16) object->s32_20);
            adjustment = object->s32_4;
            temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
            shift = object->s32_10;
            offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
            call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
            size = (u32) object->u16_22;
          }
          bits = *walk_ptr;
          walk_ptr = (u16 *) (((u8 *) walk_ptr) + 2);
          adjustment = adjustment | (((u32) bits) << (delta & 0x1f));
        }
      }

      delta = element_count & 0x10;
      while (stride = distance, delta != 0)
      {
        delta = adjustment & 0xff;
        adjustment = adjustment >> 8;
        distance = stride - 8;
        if (((s32) (stride - 8)) < 0)
        {
          distance = stride + 8;
          if (walk_ptr == temp_ptr)
          {
            object->s32_4 = adjustment;
            GT_STORE_P(object->ptr_c , (void *) temp_ptr);
            GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
            GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
            object->s16_20 = (s16) distance;
            object->u16_22 = (s16) size;
            GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
            GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
            walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
            distance = (u32) ((s16) object->s32_20);
            adjustment = object->s32_4;
            temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
            shift = object->s32_10;
            offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
            call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
            size = (u32) object->u16_22;
          }
          bits = *walk_ptr;
          walk_ptr = (u16 *) (((u8 *) walk_ptr) + 2);
          adjustment = adjustment | (((u32) bits) << (distance & 0x1f));
        }
      }

      position_ptr = (void *) ((__INTPTR_TYPE__) 2);
      if ((element_count & 2) == 0)
      {
        delta = adjustment >> 1;
      }
      else
      {
        while (1)
        {
          position_ptr = ((u8 *) position_ptr) + (-1);
          delta = stride - 8;
          if (position_ptr == ((void *) ((__INTPTR_TYPE__) (-1))))
            break;
          adjustment = adjustment >> 8;
          if (((s32) delta) < 0)
          {
            delta = stride + 8;
            if (walk_ptr == temp_ptr)
            {
              object->s32_4 = adjustment;
              GT_STORE_P(object->ptr_c , (void *) temp_ptr);
              GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
              GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
              object->s16_20 = (s16) delta;
              object->u16_22 = (s16) size;
              GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
              GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
              temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
              shift = object->s32_10;
              offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
              call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
              size = (u32) object->u16_22;
              walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
              delta = (u32) ((s16) object->s32_20);
              adjustment = object->s32_4;
            }
            bits = *walk_ptr;
            walk_ptr = (u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + 2));
            adjustment = adjustment | (((u32) bits) << (delta & 0x1f));
          }
          stride = delta;
        }

        delta = adjustment >> 1;
      }
    }
    else
    {
      adjustment = distance >> 0x10;
      increment = stride;
      amount = delta - 0x20;
      if (((s32) stride) < 0)
      {
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = adjustment;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->u16_22 = (s16) size;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          object->s16_20 = (s16) delta;
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          delta = (u32) ((s16) object->s32_20);
          adjustment = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          shift = object->s32_10;
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          size = (u32) object->u16_22;
          stride = delta - 0x10;
        }
        bits = *walk_ptr;
        walk_ptr = (u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + 2));
        adjustment = adjustment | (((u32) bits) << (delta & 0x1f));
        increment = delta;
        amount = stride;
      }
      adjustment = adjustment >> 0x10;
      stride = amount - 0x10;
      if (((s32) amount) < 0)
      {
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = adjustment;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->s16_20 = (s16) increment;
          object->u16_22 = (s16) size;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          increment = (u32) ((s16) object->s32_20);
          adjustment = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          shift = object->s32_10;
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          size = (u32) object->u16_22;
          stride = increment - 0x10;
          bits = *walk_ptr;
        }
        else
        {
          bits = *walk_ptr;
          stride = amount;
        }
        walk_ptr = walk_ptr + 1;
        adjustment = adjustment | (((u32) bits) << (increment & 0x1f));
        amount = increment;
      }
      adjustment = adjustment >> 0x10;
      if (((s32) stride) < 0)
      {
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = adjustment;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->u16_22 = (s16) size;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          object->s16_20 = (s16) amount;
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          adjustment = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          shift = object->s32_10;
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          amount = (u32) ((s16) object->s32_20);
          size = (u32) object->u16_22;
        }
        bits = *walk_ptr;
        walk_ptr = walk_ptr + 1;
        adjustment = adjustment | (((u32) bits) << (amount & 0x1f));
        stride = amount;
      }
      element_count = element_count | (distance << 0x10);
      if ((element_count != 0xfff7eec5) && (element_count != 0xfefddb45))
      {
        return 0;
      }
      delta = adjustment >> 1;
    }
  }
  do
  {
    element_count = stride - 1;
    frame.slot_40 = adjustment & 1;
    if (((s32) element_count) < 0)
    {
      element_count = stride + 0xf;
      if (walk_ptr == temp_ptr)
      {
        object->s32_4 = delta;
        GT_STORE_P(object->ptr_c , (void *) temp_ptr);
        GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
        GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
        object->s16_20 = (s16) element_count;
        object->u16_22 = (s16) size;
        GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
        GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
        delta = object->s32_4;
        walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
        temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
        shift = object->s32_10;
        offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
        call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
        element_count = (u32) ((s16) object->s32_20);
        size = (u32) object->u16_22;
      }
      bits = *walk_ptr;
      walk_ptr = walk_ptr + 1;
      delta = delta | (((u32) bits) << (element_count & 0x1f));
    }
    adjustment = element_count - 2;
    distance = delta >> 2;
    delta = delta & 3;
    if (((s32) adjustment) < 0)
    {
      adjustment = element_count + 0xe;
      if (walk_ptr == temp_ptr)
      {
        object->s32_4 = distance;
        GT_STORE_P(object->ptr_c , (void *) temp_ptr);
        GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
        GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
        object->s16_20 = (s16) adjustment;
        object->u16_22 = (s16) size;
        GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
        GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
        distance = object->s32_4;
        walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
        temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
        shift = object->s32_10;
        offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
        call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
        adjustment = (u32) ((s16) object->s32_20);
        size = (u32) object->u16_22;
      }
      bits = *walk_ptr;
      walk_ptr = walk_ptr + 1;
      distance = distance | (((u32) bits) << (adjustment & 0x1f));
    }
    raw_word = (u16) size;
    if (delta == 2)
    {
      stride = adjustment - 5;
      shift = (distance & 0x1f) + 0x101;
      distance = distance >> 5;
      if (((s32) stride) < 0)
      {
        stride = adjustment + 0xb;
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = distance;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->s16_20 = (s16) stride;
          object->u16_22 = raw_word;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          distance = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          stride = (u32) ((s16) object->s32_20);
          size = (u32) object->u16_22;
        }
        bits = *walk_ptr;
        walk_ptr = walk_ptr + 1;
        distance = distance | (((u32) bits) << (stride & 0x1f));
      }
      adjustment = stride - 5;
      position_ptr = (void *) ((__INTPTR_TYPE__) ((distance & 0x1f) + 1));
      distance = distance >> 5;
      if (((s32) adjustment) < 0)
      {
        adjustment = stride + 0xb;
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = distance;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->s16_20 = (s16) adjustment;
          object->u16_22 = (s16) size;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          distance = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          adjustment = (u32) ((s16) object->s32_20);
          size = (u32) object->u16_22;
        }
        bits = *walk_ptr;
        walk_ptr = walk_ptr + 1;
        distance = distance | (((u32) bits) << (adjustment & 0x1f));
      }
      stride = adjustment - 4;
      next_ptr = (void *) ((__INTPTR_TYPE__) ((distance & 0xf) + 4));
      delta = distance >> 4;
      if (((s32) stride) < 0)
      {
        stride = adjustment + 0xc;
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = delta;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->s16_20 = (s16) stride;
          object->u16_22 = (s16) size;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          delta = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          stride = (u32) ((s16) object->s32_20);
          size = (u32) object->u16_22;
        }
        bits = *walk_ptr;
        walk_ptr = walk_ptr + 1;
        delta = delta | (((u32) bits) << (stride & 0x1f));
      }
      raw_word = (u16) size;
      if (next_ptr == 0)
      {
        range_ptr = (void *) gen_arru8_004dcc50;
      }
      else
      {
        range_ptr = (void *) gen_arru8_004dcc50;
        do
        {
          frame.slot_1a0[*range_ptr] = ((u8) delta) & 7;
          delta = delta >> 3;
          range_ptr = range_ptr + 1;
          adjustment = stride - 3;
          if (((s32) (stride - 3)) < 0)
          {
            adjustment = stride + 0xd;
            if (temp_ptr == walk_ptr)
            {
              object->s32_4 = delta;
              GT_STORE_P(object->ptr_c , (void *) temp_ptr);
              GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
              GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
              object->s16_20 = (s16) adjustment;
              object->u16_22 = (s16) size;
              GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
              GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
              walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
              adjustment = (u32) ((s16) object->s32_20);
              delta = object->s32_4;
              temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
              offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
              call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
              size = (u32) object->u16_22;
            }
            bits = *walk_ptr;
            walk_ptr = walk_ptr + 1;
            delta = delta | (((u32) bits) << (adjustment & 0x1f));
          }
          stride = adjustment;
          raw_word = (u16) size;
        }
        while ((gen_arru8_004dcc50 + 4 + (distance & 0xf)) != range_ptr);
      }
      next_ptr = (void *) ((__INTPTR_TYPE__) (0x13 - ((s32) ((__INTPTR_TYPE__) next_ptr))));
      if (next_ptr == 0)
      {
        next_ptr = (void *) GT_LOAD_P(void, object->voidptr_24);
      }
      else
      {
        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) range_ptr)) + ((u32) ((__UINTPTR_TYPE__) next_ptr))));
        do
        {
          word = *range_ptr;
          range_ptr = range_ptr + 1;
          frame.slot_1a0[word] = 0;
        }
        while (aux_ptr != range_ptr);
        next_ptr = (void *) GT_LOAD_P(void, object->voidptr_24);
      }
      object->s32_4 = delta;
      GT_STORE_P(object->ptr_8 , (void *) walk_ptr);
      GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
      GT_STORE_P(object->ptr_c , (void *) temp_ptr);
      GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
      object->s16_20 = (s16) stride;
      object->u16_22 = raw_word;
      offset = FUN_00320df8(next_ptr, 0x600, frame.slot_1a0, 0x13, 7, 0, 0);
      limit_ptr = shift + position_ptr;
      if (offset < 0)
      {
        return 0;
      }
      size = object->s32_4;
      walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
      temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
      offset = object->s32_18;
      field_value = object->s32_1c;
      adjustment = (u32) ((s16) object->s32_20);
      raw_word = object->u16_22;
      if (limit_ptr == 0)
      {
        next_ptr = (void *) GT_LOAD_P(void, object->voidptr_24);
      }
      else
      {
        offset_ptr = (void *) frame.slot_182;
        bits = 0;
        do
        {
          object_ptr = (next_ptr + 4) + ((size & 0x7f) * 4);
          stride = (u32) object_ptr->u8_3;
          state = object_ptr->u16_0;
          delta = adjustment - stride;
          size = size >> (stride & 0x1f);
          if (((s32) delta) < 0)
          {
            delta = delta + 0x10;
            if (walk_ptr == temp_ptr)
            {
              object->s32_4 = size;
              GT_STORE_P(object->ptr_c , (void *) temp_ptr);
              object->s32_18 = offset;
              object->s32_1c = field_value;
              object->s16_20 = (s16) delta;
              object->u16_22 = raw_word;
              GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
              GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
              size = object->s32_4;
              walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
              temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
              offset = object->s32_18;
              field_value = object->s32_1c;
              delta = (u32) ((s16) object->s32_20);
              raw_word = object->u16_22;
            }
            value = *walk_ptr;
            walk_ptr = walk_ptr + 1;
            size = size | (((u32) value) << (delta & 0x1f));
          }
          if (state < 0x10)
          {
            *offset_ptr = (s8) state;
            limit_ptr = limit_ptr + (-1);
            offset_ptr = offset_ptr + 1;
            adjustment = delta;
          }
          else
          {
            if (state == 0x10)
            {
              adjustment = delta - 2;
              byte_offset = (size & 3) + 3;
              size = size >> 2;
              state = bits;
              if (((s32) adjustment) < 0)
              {
                adjustment = delta + 0xe;
                if (walk_ptr == temp_ptr)
                {
                  object->s32_4 = size;
                  GT_STORE_P(object->ptr_c , (void *) temp_ptr);
                  object->s32_18 = offset;
                  object->s32_1c = field_value;
                  object->s16_20 = (s16) adjustment;
                  object->u16_22 = raw_word;
                  GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
                  GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
                  size = object->s32_4;
                  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
                  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
                  offset = object->s32_18;
                  field_value = object->s32_1c;
                  adjustment = (u32) ((s16) object->s32_20);
                  raw_word = object->u16_22;
                }
                bits = *walk_ptr;
                walk_ptr = walk_ptr + 1;
                size = size | (((u32) bits) << (adjustment & 0x1f));
              }
            }
            else
            {
              if (state == 0x11)
              {
                adjustment = delta - 3;
                byte_offset = (size & 7) + 3;
                size = size >> 3;
                if ((-1) < ((s32) adjustment))
                  goto label_1;
                adjustment = delta + 0xd;
                if (walk_ptr == temp_ptr)
                {
                  (void) data_word;
                  goto label_2;
                }
              }
              else
              {
                if (state != 0x12)
                {
                  return 0;
                }
                adjustment = delta - 7;
                byte_offset = (size & 0x7f) + 0xb;
                size = size >> 7;
                if ((-1) < ((s32) adjustment))
                {
                  label_1:
                  state = 0;

                  goto label_3;
                }
                adjustment = delta + 9;
                if (walk_ptr == temp_ptr)
                {
                  (void) data_word;
                  label_2:
                  object->s32_4 = size;

                  GT_STORE_P(object->ptr_c , (void *) temp_ptr);
                  object->s32_18 = offset;
                  object->s32_1c = field_value;
                  object->s16_20 = (s16) adjustment;
                  object->u16_22 = raw_word;
                  GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
                  GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
                  size = object->s32_4;
                  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
                  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
                  offset = object->s32_18;
                  field_value = object->s32_1c;
                  adjustment = (u32) ((s16) object->s32_20);
                  raw_word = object->u16_22;
                }
              }
              bits = *walk_ptr;
              state = 0;
              walk_ptr = walk_ptr + 1;
              size = size | (((u32) bits) << (adjustment & 0x1f));
            }
            label_3:
            if (((s32) (__INTPTR_TYPE__) limit_ptr) < ((s32) (__INTPTR_TYPE__) byte_offset))
            {
              return 0;
            }

            if (byte_offset != 0)
            {
              call_ptr = offset_ptr + byte_offset;
              *offset_ptr = (s8) state;
              while (offset_ptr = offset_ptr + 1, offset_ptr != call_ptr)
              {
                *offset_ptr = (s8) state;
              }

            }
            limit_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) limit_ptr)) - byte_offset));
          }
          bits = state;
        }
        while (limit_ptr != 0);
        next_ptr = (void *) GT_LOAD_P(void, object->voidptr_24);
      }
      object->s32_4 = size;
      GT_STORE_P(object->ptr_8 , (void *) walk_ptr);
      GT_STORE_P(object->ptr_c , (void *) temp_ptr);
      object->s32_18 = offset;
      object->s32_1c = field_value;
      object->s16_20 = (s16) adjustment;
      object->u16_22 = raw_word;
      offset = FUN_edd6_00320df8(next_ptr, 0x600, frame.slot_182, shift, 9, gen_arru8_004dcbd4, 0x101);
      if (offset < 0)
      {
        return 0;
      }
      limit_ptr = next_ptr + (offset * 4);
      shift = FUN_1dcc_00320df8(limit_ptr, 0x600 - offset, frame.slot_182 + shift, position_ptr, 6, gen_arru8_004dcb5c, 0);
      if (shift < 0)
      {
        return 0;
      }
      shift = FUN_0032131c(object, next_ptr, limit_ptr);
      if (shift == 0)
      {
        return 0;
      }
      adjustment = object->s32_4;
      label_4:
      walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);

      temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
      shift = object->s32_10;
      offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
      call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
      stride = (u32) ((s16) object->s32_20);
      size = (u32) object->u16_22;
    }
    else
    {
      if (delta != 0)
      {
        if (delta != 1)
        {
          return 0;
        }
        scan_ptr = &frame.slot_f2;
        frame.slot_182[0] = 8;
        cursor = (void *) frame.slot_182;
        while (cursor = cursor + 1, scan_ptr != cursor)
        {
          *cursor = 8;
        }

        cursor = &frame.slot_82;
        frame.slot_f2 = 9;
        while (scan_ptr = scan_ptr + 1, cursor != scan_ptr)
        {
          *scan_ptr = 9;
        }

        scan_ptr = &frame.slot_6a;
        frame.slot_82 = 7;
        while (cursor = cursor + 1, scan_ptr != cursor)
        {
          *cursor = 7;
        }

        frame.slot_6a = 8;
        while (scan_ptr = scan_ptr + 1, frame.slot_62 != scan_ptr)
        {
          *scan_ptr = 8;
        }

        frame.slot_1a0[0] = 5;
        range_ptr = (void *) frame.slot_1a0;
        while (range_ptr = range_ptr + 1, range_ptr != frame.slot_182)
        {
          *range_ptr = 5;
        }

        next_ptr = (void *) GT_LOAD_P(void, object->voidptr_24);
        object->s32_4 = distance;
        GT_STORE_P(object->ptr_8 , (void *) walk_ptr);
        GT_STORE_P(object->ptr_c , (void *) temp_ptr);
        GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
        GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
        object->s16_20 = (s16) adjustment;
        object->u16_22 = raw_word;
        shift = FUN_edd6_00320df8(next_ptr, 0x600, range_ptr, 0x120, 9, gen_arru8_004dcbd4, 0x101);
        position_ptr = next_ptr + (shift * 4);
        FUN_edd6_00320df8(position_ptr, 0x600 - shift, frame.slot_1a0, 0x1e, 5, gen_arru8_004dcb5c, 0);
        shift = FUN_0032131c(object, next_ptr, position_ptr);
        if (shift == 0)
        {
          return 0;
        }
        adjustment = object->s32_4;
        goto label_4;
      }
      stride = adjustment - (adjustment & 7);
      distance = distance >> (adjustment & 7);
      if (((s32) stride) < 0)
      {
        stride = stride + 0x10;
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = distance;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->s16_20 = (s16) stride;
          object->u16_22 = raw_word;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          distance = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          shift = object->s32_10;
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          stride = (u32) ((s16) object->s32_20);
          size = (u32) object->u16_22;
        }
        bits = *walk_ptr;
        walk_ptr = walk_ptr + 1;
        distance = distance | (((u32) bits) << (stride & 0x1f));
      }
      element_count = stride - 0x10;
      increment = distance >> 0x10;
      delta = stride - 0x20;
      if (((s32) element_count) < 0)
      {
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = increment;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->u16_22 = (s16) size;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          object->s16_20 = (s16) stride;
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          stride = (u32) ((s16) object->s32_20);
          increment = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          shift = object->s32_10;
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          size = (u32) object->u16_22;
          element_count = stride - 0x10;
        }
        bits = *walk_ptr;
        walk_ptr = walk_ptr + 1;
        increment = increment | (((u32) bits) << (stride & 0x1f));
        delta = element_count;
        element_count = stride;
      }
      adjustment = increment >> 0x10;
      if (((s32) delta) < 0)
      {
        if (walk_ptr == temp_ptr)
        {
          object->s32_4 = adjustment;
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->u16_22 = (s16) size;
          GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
          object->s16_20 = (s16) element_count;
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
          adjustment = object->s32_4;
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          shift = object->s32_10;
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          element_count = (u32) ((s16) object->s32_20);
          size = (u32) object->u16_22;
        }
        bits = *walk_ptr;
        walk_ptr = walk_ptr + 1;
        adjustment = adjustment | (((u32) bits) << (element_count & 0x1f));
        delta = element_count;
      }
      element_count = 0;
      if ((distance & 0xffff) != ((increment & 0xffff) ^ 0xffff))
      {
        return 0;
      }
      while (1)
      {
        stride = delta;
        if (element_count == (distance & 0xffff))
          break;
        *offset_ptr = (s8) adjustment;
        element_count = element_count + 1;
        offset_ptr = offset_ptr + 1;
        if (shift != 0)
        {
          *((s8 *) ((__INTPTR_TYPE__) (shift + size))) = (s8) adjustment;
          size = (size + 1) & 0x7fff;
        }
        if (call_ptr == offset_ptr)
        {
          object->s32_4 = adjustment;
          GT_STORE_P(object->ptr_8 , (void *) walk_ptr);
          GT_STORE_P(object->ptr_c , (void *) temp_ptr);
          GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
          object->u16_22 = (s16) size;
          GT_STORE_P(object->ptr_18 , (void *) ((void *) call_ptr));
          object->s16_20 = (s16) stride;
          GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_c)(object);
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          stride = (u32) ((s16) object->s32_20);
          adjustment = object->s32_4;
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          size = (u32) object->u16_22;
          shift = object->s32_10;
        }
        adjustment = adjustment >> 8;
        delta = stride - 8;
        if (((s32) (stride - 8)) < 0)
        {
          delta = stride + 8;
          if (walk_ptr == temp_ptr)
          {
            object->s32_4 = adjustment;
            GT_STORE_P(object->ptr_c , (void *) temp_ptr);
            GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
            GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
            object->s16_20 = (s16) delta;
            object->u16_22 = (s16) size;
            GT_STORE_P(object->ptr_8 , (void *) temp_ptr);
            GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_8)(object);
            temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
            offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
            call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
            size = (u32) object->u16_22;
            walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
            adjustment = object->s32_4;
            delta = (u32) ((s16) object->s32_20);
            shift = object->s32_10;
          }
          bits = *walk_ptr;
          walk_ptr = walk_ptr + 1;
          adjustment = adjustment | (((u32) bits) << (delta & 0x1f));
        }
      }

    }
    delta = adjustment >> 1;
    if (frame.slot_40 != 0)
    {
      object->s32_4 = adjustment;
      GT_STORE_P(object->ptr_8 , (void *) walk_ptr);
      GT_STORE_P(object->ptr_c , (void *) temp_ptr);
      GT_STORE_P(object->ptr_18 , (void *) ((void *) offset_ptr));
      GT_STORE_P(object->ptr_1c , (void *) ((void *) call_ptr));
      object->s16_20 = (s16) stride;
      object->u16_22 = (s16) size;
      GT_LOAD_FN(Vcall_00321968_1, GT_LOAD_P(Vtable_00321968_object, object->ptr_0)->ptr_c)(object);
      return 1;
    }
  }
  while (1);
}
