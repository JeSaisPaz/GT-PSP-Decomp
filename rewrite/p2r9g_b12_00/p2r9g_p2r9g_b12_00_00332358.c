/* GT PSP EBOOT 0x00332358 - leaf helper */
#include "p2r9g_b12_00.h"
s32 p2r9g_p2r9g_b12_00_00332358(Arg0Object_3f2ffd *object, s32 value2, u32 *object3)
{
  Frame_00332358 frame;
  u8 state;
  s8 offset;
  u32 delta;
  u32 distance;
  u32 word;
  LocalView_p2r9g_b12_00_00332358_ptr *object_ptr;
  s32 stride;
  s32 amount;
  LocalView_p2r9g_b12_00_00332358_ptr2 *item_ptr;
  s32 adjustment;
  u8 *aux_ptr;
  u32 increment;
  u8 *cursor;
  u32 value;
  u32 shift;
  u32 size;
  u32 result;
  LocalView_p2r9g_b12_00_00332358_ptr5 *node_ptr;
  s32 byte_offset;
  LocalView_p2r9g_b12_00_00332358_ptr6 *record_ptr;
  s32 element_count;
  object->s32_8 = value2;
  object->s32_4 = value2;
  object->s32_1c = 0;
  GT_STORE_P(frame.slot_48 , (void *) object3);
  label_1:
  stride = object->s32_8;

  label_2:
  GT_STORE_P(frame.slot_310 , (void *) FUN_00331ed0(stride, 0x25));

  if (((void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)) != GT_LOAD_P(void, object->voidptr_4))
  {
    stride = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, GT_LOAD_P(void, object->voidptr_4), (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)) - ((u8 *) GT_LOAD_P(void, object->voidptr_4))));
    if (stride == (-1))
    {
      return -1;
    }
    object->s32_1c = stride + object->s32_1c;
  }
  item_ptr = (LocalView_p2r9g_b12_00_00332358_ptr2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)) + 1);
  if (GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)->s8_0 != '%')
  {
    return object->s32_1c;
  }
  if (((s8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310))[1] != '%')
  {
    GT_STORE_P(object->ptr_8 , (void *) ((void *) item_ptr));
    result = 0;
    GT_STORE_P(frame.slot_310 , (void *) item_ptr);
    do
    {
      stride = (s32) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)->s8_0;
      switch (stride)
      {
        case 0x20:
          result = result | 8;
          break;

        case 0x21:

        case 0x22:

        case 0x24:

        case 0x25:

        case 0x26:

        case 0x27:

        case 0x28:

        case 0x29:

        case 0x2a:

        case 0x2c:

        case 0x2e:

        case 0x2f:
          goto label_3;

        case 0x23:
          result = result | 0x10;
          break;

        case 0x2b:
          result = result | 2;
          break;

        case 0x2d:
          result = result | 1;
          break;

        case 0x30:
          result = result | 4;
          break;

        default:
          goto label_4;

      }

      GT_STORE_P(frame.slot_310 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)) + 1));
    }
    while (1);
  }
  GT_STORE_P(object->ptr_4 , (void *) ((void *) item_ptr));
  GT_STORE_P(frame.slot_310 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)) + 2));
  GT_STORE_P(object->ptr_8 , (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310));
  goto label_1;
  label_3:
  label_4:
  object->s32_c = result;


  if ((stride - 0x30U) < 10)
  {
    frame.slot_38 = result;
    delta = FUN_003322f0(&frame.slot_310);
    stride = (s32) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)->s8_0;
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310);
    result = frame.slot_38;
  }
  else
  {
    delta = 0;
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310);
    if (stride == 0x2a)
    {
      delta = GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr5, frame.slot_48)->u32_0;
      GT_STORE_P(frame.slot_48 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr5, frame.slot_48)) + 4));
      if (((s32) delta) < 0)
      {
        delta = -delta;
        result = result | 2;
      }
      item_ptr = (LocalView_p2r9g_b12_00_00332358_ptr2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)) + 1);
      stride = (s32) ((s8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310))[1];
    }
  }
  object->s32_10 = delta;
  size = 0xffffffff;
  GT_STORE_P(frame.slot_310 , (void *) item_ptr);
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr5, frame.slot_48);
  if (stride == 0x2e)
  {
    GT_STORE_P(frame.slot_310 , (void *) (&item_ptr->s8_1));
    if ((((s32) item_ptr->s8_1) - 0x30U) < 10)
    {
      frame.slot_38 = result;
      size = FUN_003322f0(&frame.slot_310);
      result = frame.slot_38;
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr5, frame.slot_48);
      label_5:
      if (((s32) size) < 0)
      {
        size = 0;
      }

    }
    else
    {
      size = 0;
      if (item_ptr->s8_1 == 0x2a)
      {
        GT_STORE_P(frame.slot_310 , (void *) (((void *) item_ptr) + 2));
        node_ptr = (LocalView_p2r9g_b12_00_00332358_ptr5 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr5, frame.slot_48)) + 4);
        size = GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr5, frame.slot_48)->u32_0;
        goto label_5;
      }
    }
    stride = (s32) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)->s8_0;
  }
  object->s32_14 = size;
  if (stride == 0x4c)
  {
    amount = 3;
    stride = (s32) ((s8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310))[1];
    item_ptr = (LocalView_p2r9g_b12_00_00332358_ptr2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)) + 1);
  }
  else
    if (stride == 0x68)
  {
    amount = 1;
    stride = (s32) ((s8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310))[1];
    item_ptr = (LocalView_p2r9g_b12_00_00332358_ptr2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)) + 1);
  }
  else
  {
    amount = 0;
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310);
    if (stride == 0x6c)
    {
      item_ptr = (LocalView_p2r9g_b12_00_00332358_ptr2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)) + 1);
      stride = (s32) ((s8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310))[1];
      amount = 2;
      if (stride == 0x6c)
      {
        item_ptr = (LocalView_p2r9g_b12_00_00332358_ptr2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310)) + 2);
        amount = 3;
        stride = (s32) ((s8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310))[2];
      }
    }
  }
  GT_STORE_P(frame.slot_310 , (void *) (&item_ptr->s8_1));
  GT_STORE_P(object->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr2, frame.slot_310));
  object->s32_18 = amount;
  switch (stride)
  {
    case 0x45:

    case 0x65:
      frame.slot_50 = stride;
      goto label_6;

    default:
      goto label_7;

    case 0x47:

    case 0x67:
      result = result | 0x40;
      frame.slot_50 = -1;
      if (((s32) size) < 1)
    {
      size = 1;
    }
      goto label_8;

    case 99:
      GT_STORE_P(frame.slot_48 , (void *) (&node_ptr->u32_4));
      frame.slot_2f8 = (u8) node_ptr->u32_0;
      stride = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, &frame.slot_2f8, 1);
      if (stride == (-1))
    {
      return -1;
    }
      object->s32_1c = stride + object->s32_1c;
      goto label_1;

    case 100:

    case 0x69:
      label_9:
    element_count = -1;

      shift = 0;
      byte_offset = 0;
      adjustment = 1;
      break;

    case 0x66:
      frame.slot_50 = 0;
      label_6:
    if (((s32) size) < 0)
    {
      size = 6;
    }

      label_8:
    GT_STORE_P(frame.slot_48 , (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) node_ptr)) + 7U) & 0xfffffff8)));

      frame.slot_308 = GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr5, frame.slot_48)->u32_0;
      frame.slot_304 = (u32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr5, frame.slot_48))[1];
      frame.slot_60 = 0x20;
      if ((result & 8) == 0)
    {
      frame.slot_60 = 0;
    }
      if ((result & 2) != 0)
    {
      frame.slot_60 = 0x2b;
    }
      GT_STORE_P(frame.slot_48 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00332358_ptr5, frame.slot_48)) + 8));
      if (((s32) frame.slot_304) < 0)
    {
      frame.slot_304 = frame.slot_304 & 0x7fffffff;
      frame.slot_60 = 0x2d;
    }
      frame.slot_54 = 0;
      if ((frame.slot_308 != 0) || (frame.slot_304 != 0))
    {
      amount = 0;
      adjustment = 0x279;
      while (1)
      {
        byte_offset = (amount + adjustment) >> 1;
        shift = *((u32 *) (gen_arru8_0048fd10 + (byte_offset * 8)));
        distance = *((u32 *) (gen_arru8_0048fd10 + (byte_offset * 8) + 4));
        if ((shift == frame.slot_308) && ((frame.slot_54 = byte_offset, distance == frame.slot_304)))
          break;
        frame.slot_54 = amount;
        if (amount == byte_offset)
          break;
        if (frame.slot_304 < distance)
        {
          adjustment = byte_offset;
        }
        else
          if (frame.slot_304 == distance)
        {
          if (frame.slot_308 < shift)
          {
            adjustment = byte_offset;
          }
          else
          {
            amount = byte_offset;
          }
        }
        else
        {
          amount = byte_offset;
        }
      }

      frame.slot_54 = frame.slot_54 + (-0x144);
    }
      if ((frame.slot_50 < 0) && ((frame.slot_54 < (-4)) || ((frame.slot_50 = 0, ((s32) size) <= frame.slot_54))))
    {
      frame.slot_50 = stride + (-2);
    }
      stride = size + 1;
      amount = frame.slot_54 + 0x144;
      adjustment = 1;
      if (frame.slot_50 == 0)
    {
      adjustment = frame.slot_54 + 1;
      if (frame.slot_54 < 0)
      {
        frame.slot_54 = 0;
        adjustment = 1;
        amount = 0x144;
      }
      stride = stride + frame.slot_54;
    }
      shift = (frame.slot_304 >> 0x14) & 0x7ff;
      frame.slot_2fc = frame.slot_304 & 0xfffff;
      if (shift != 0)
    {
      frame.slot_2fc = frame.slot_2fc | 0x100000;
    }
      if (amount < stride)
    {
      stride = amount;
    }
      frame.slot_5c = 0;
      frame.slot_300 = frame.slot_308;
      if (0 < stride)
    {
      record_ptr = (LocalView_p2r9g_b12_00_00332358_ptr6 *) (gen_arru8_0048fd10 + (amount * 8));
      amount = 0;
      byte_offset = 0;
      do
      {
        increment = (((u32) record_ptr->u32_4) >> 0x14) & 0x7ff;
        distance = record_ptr->u32_4 & 0xfffff;
        if (increment != 0)
        {
          distance = distance | 0x100000;
        }
        increment = shift - increment;
        element_count = 0;
        offset = '\0';
        if ((-1) < ((s32) increment))
        {
          value = frame.slot_300 >> 1;
          word = frame.slot_300 << (increment & 0x1f);
          shift = shift - increment;
          frame.slot_300 = word;
          frame.slot_2fc = (value >> ((~increment) & 0x1f)) | (frame.slot_2fc << (increment & 0x1f));
          if ((increment & 0x20) != 0)
          {
            frame.slot_300 = 0;
            frame.slot_2fc = word;
          }
          frame.slot_3c = size;
          frame.slot_38 = result;
          element_count = FUN_0042c29c(&frame.slot_300, increment & 0x20, record_ptr->u32_0, distance);
          offset = (s8) element_count;
          size = frame.slot_3c;
          result = frame.slot_38;
          if (((frame.slot_300 != 0) || (frame.slot_2fc != 0)) && ((distance = frame.slot_300, frame.slot_2fc < 0x100000)))
          {
            do
            {
              frame.slot_300 = distance << 1;
              frame.slot_2fc = (distance >> 0x1f) | (frame.slot_2fc << 1);
              shift = shift - 1;
              distance = frame.slot_300;
            }
            while (frame.slot_2fc < 0x100000);
          }
        }
        if (amount == adjustment)
        {
          frame.slot_2e8[adjustment] = '.';
          amount = adjustment + 1;
          frame.slot_5c = adjustment;
        }
        frame.slot_2e8[amount] = offset + '0';
        amount = amount + 1;
        byte_offset = byte_offset + 1;
        record_ptr = ((void *) record_ptr) + (-8);
        if (element_count != 0)
        {
          frame.slot_5c = amount;
        }
      }
      while (stride != byte_offset);
    }
      state = frame.slot_60 != 0;
      if (frame.slot_50 == 0)
    {
      if ((size != 0) || ((result & 0x10) != 0))
      {
        frame.slot_5c = frame.slot_5c + ((u32) (adjustment == frame.slot_5c));
      }
      amount = 0;
      stride = ((size + frame.slot_54) + 2) - frame.slot_5c;
    }
    else
    {
      stride = (size + 2) - frame.slot_5c;
      if ((((result & 0x40) != 0) && ((stride = 0, (result & 0x10) != 0))) && (frame.slot_5c == 1))
      {
        stride = 0;
        frame.slot_5c = 2;
      }
      amount = 5;
      if ((frame.slot_54 + 99U) < 199)
      {
        amount = 4;
      }
    }
      amount = ((amount + stride) + ((u32) state)) + frame.slot_5c;
      adjustment = 0;
      byte_offset = 0;
      if (amount < ((s32) delta))
    {
      amount = delta - amount;
      adjustment = amount;
      if ((result & 4) == 0)
      {
        adjustment = 0;
        byte_offset = amount;
        if ((result & 1) == 0)
        {
          for (; amount != 0; amount = amount - adjustment)
          {
            if (amount < 0x11)
            {
              adjustment = amount;
            }
            else
            {
              adjustment = 0x10;
            }
            byte_offset = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, gen_arru8_0048fbc0, adjustment);
            if (byte_offset == (-1))
            {
              return -1;
            }
            object->s32_1c = byte_offset + object->s32_1c;
          }

          adjustment = 0;
          byte_offset = 0;
        }
      }
    }
      if (state != 0)
    {
      frame.slot_2f8 = (u8) frame.slot_60;
      amount = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, &frame.slot_2f8, 1);
      if (amount == (-1))
      {
        return -1;
      }
      object->s32_1c = amount + object->s32_1c;
    }
      for (; adjustment != 0; adjustment = adjustment - amount)
    {
      if (adjustment < 0x11)
      {
        amount = adjustment;
      }
      else
      {
        amount = 0x10;
      }
      element_count = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, gen_arru8_0048fbb0, amount);
      if (element_count == (-1))
      {
        return -1;
      }
      object->s32_1c = element_count + object->s32_1c;
    }

      if (frame.slot_5c != 0)
    {
      amount = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, frame.slot_2e8, frame.slot_5c);
      if (amount == (-1))
      {
        return -1;
      }
      object->s32_1c = amount + object->s32_1c;
    }
      if (stride != 0)
    {
      do
      {
        if (stride < 0x11)
        {
          amount = stride;
        }
        else
        {
          amount = 0x10;
        }
        adjustment = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, gen_arru8_0048fbb0, amount);
        if (adjustment == (-1))
        {
          return -1;
        }
        stride = stride - amount;
        object->s32_1c = adjustment + object->s32_1c;
      }
      while (stride != 0);
    }
      if (frame.slot_50 != 0)
    {
      frame.slot_2f8 = (u8) frame.slot_50;
      frame.slot_2f7 = 0x2b;
      frame.slot_30c = frame.slot_54;
      if (frame.slot_54 < 0)
      {
        frame.slot_30c = -frame.slot_54;
        frame.slot_2f7 = 0x2d;
      }
      stride = FUN_0042c3c4(&frame.slot_30c, 100);
      item_ptr = (void *) (&frame.slot_2f6);
      if (stride != 0)
      {
        frame.slot_2f6 = ((s8) stride) + '0';
        item_ptr = (void *) frame.slot_2f5;
      }
      offset = FUN_0042c3c4(&frame.slot_30c, 10);
      item_ptr->s8_0 = offset + '0';
      (void) stride;
      item_ptr->s8_1 = ((s8) frame.slot_30c) + '0';
      stride = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, &frame.slot_2f8, gt_ptr_from_u32(gt_u32_from_ptr((void *) item_ptr) + 2 - gt_u32_from_ptr(&frame.slot_2f8)));
      if (stride == (-1))
      {
        return -1;
      }
      object->s32_1c = stride + object->s32_1c;
    }
      if (byte_offset == 0)
    {
      stride = object->s32_8;
    }
    else
    {
      do
      {
        if (byte_offset < 0x11)
        {
          stride = byte_offset;
        }
        else
        {
          stride = 0x10;
        }
        amount = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, gen_arru8_0048fbc0, stride);
        if (amount == (-1))
        {
          return -1;
        }
        byte_offset = byte_offset - stride;
        object->s32_1c = amount + object->s32_1c;
      }
      while (byte_offset != 0);
      stride = object->s32_8;
    }
      goto label_2;

    case 0x6f:
      stride = 0x6f;
      if ((result & 0x10) == 0)
    {
      element_count = 0;
      shift = 0;
      byte_offset = 0;
      adjustment = 0;
    }
    else
    {
      element_count = 0;
      shift = 0x3001;
      byte_offset = 0;
      adjustment = 0;
    }
      break;

    case 0x70:
      result = result | 0x10;
      stride = 0x78;
      amount = 0;

    case 0x58:

    case 0x78:
      if ((result & 0x10) == 0)
    {
      element_count = 0;
      shift = 0;
      byte_offset = 0;
      adjustment = 2;
    }
    else
    {
      shift = (stride << 0x10) | 0x3002;
      element_count = 0;
      byte_offset = 0;
      adjustment = 2;
    }
      break;

    case 0x73:
      GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(void, node_ptr->voidptr_0));
      GT_STORE_P(frame.slot_48 , (LocalView_p2r9g_b12_00_00332358_ptr5 *) (((u8 *) node_ptr) + 4));
      if (GT_LOAD_P(s8, frame.slot_4c) == 0)
    {
      GT_STORE_P(frame.slot_4c , (void *) gen_str_004b1530);
    }
      frame.slot_3c = size;
      frame.slot_38 = result;
      result = FUN_192f_00331f60(GT_LOAD_P(s8, frame.slot_4c));
      distance = result;
      if (((-1) < ((s32) frame.slot_3c)) && ((distance = frame.slot_3c, ((s32) result) <= ((s32) frame.slot_3c))))
    {
      distance = result;
    }
      element_count = 0;
      shift = 0;
      increment = 0;
      amount = 0;
      stride = 0;
      result = frame.slot_38;
      goto label_10;

    case 0x74:
      stride = 0x74;
      if (((s32) size) < 1)
      goto label_9;
      element_count = -1;
      shift = 0;
      byte_offset = 1;
      adjustment = 1;
      break;

    case 0x75:
      stride = 0x75;
      element_count = 0;
      shift = 0;
      byte_offset = 0;
      adjustment = 1;

  }

  if (amount == 0)
  {
    distance = node_ptr->u32_0;
    increment = ((s32) distance) >> 0x1f;
    frame.slot_304 = 0;
    frame.slot_308 = distance;
    GT_STORE_P(frame.slot_48 , ((void *) node_ptr) + 4);
  }
  else
    if ((amount - 2U) < 2)
  {
    node_ptr = (LocalView_p2r9g_b12_00_00332358_ptr5 *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) node_ptr)) + 7U) & 0xfffffff8));
    distance = node_ptr->u32_0;
    increment = node_ptr->u32_4;
    frame.slot_308 = distance;
    frame.slot_304 = increment;
    GT_STORE_P(frame.slot_48 , ((void *) node_ptr) + 8);
  }
  else
    if (amount == 1)
  {
    distance = node_ptr->u32_0;
    increment = ((s32) distance) >> 0x1f;
    frame.slot_308 = distance & 0xffff;
    frame.slot_304 = 0;
    GT_STORE_P(frame.slot_48 , ((void *) node_ptr) + 4);
  }
  else
  {
    frame.slot_308 = 0;
    distance = 0;
    increment = 0;
    frame.slot_304 = 0;
    GT_STORE_P(frame.slot_48 , (void *) node_ptr);
  }
  if (element_count < 0)
  {
    element_count = 0x20;
    if ((result & 8) == 0)
    {
      element_count = 0;
    }
    if ((result & 2) != 0)
    {
      element_count = 0x2b;
    }
    if (((s32) increment) < 0)
    {
      frame.slot_308 = -distance;
      frame.slot_304 = (-((u32) (frame.slot_308 != 0))) - increment;
      element_count = 0x2d;
    }
  }
  if (adjustment == 1)
  {
    GT_STORE_P(frame.slot_58 , 0);
    frame.slot_40 = shift;
    frame.slot_3c = size;
    frame.slot_38 = result;
    stride = FUN_00325070(frame.slot_308, frame.slot_304);
    distance = stride + 1;
    size = frame.slot_3c;
    if (byte_offset != 0)
    {
      if (((s32) distance) <= ((s32) frame.slot_3c))
      {
        distance = frame.slot_3c + 1;
      }
      GT_STORE_P(frame.slot_58 , (void *) (frame.slot_6f + ((s32) (-frame.slot_3c))));
      distance = distance + 1;
      size = 0xffffffff;
    }
    item_ptr = (void *) (frame.slot_6f + ((s32) (1 - distance)));
    shift = frame.slot_40;
    result = frame.slot_38;
    if ((-1) < ((s32) ((distance - byte_offset) + (-1))))
    {
      stride = 0;
      do
      {
        frame.slot_40 = shift;
        frame.slot_3c = size;
        frame.slot_38 = result;
        /* u64 power of ten for this digit, from the table at 0x48f940 (largest first); a1 is unused. */
        offset = FUN_192f_0042c29c(&frame.slot_308, 0, gen_arru32_0048f940[(s32) (((distance - byte_offset) - 1 - stride) * 2)], gen_arru32_0048f940[(s32) ((((distance - byte_offset) - 1 - stride) * 2) + 1)]);
        result = frame.slot_38;
        size = frame.slot_3c;
        shift = frame.slot_40;
        if (((void *) GT_LOAD_P(s8, frame.slot_58)) == item_ptr)
        {
          item_ptr->s8_0 = '.';
          item_ptr = ((void *) item_ptr) + 1;
        }
        stride = stride + 1;
        item_ptr->s8_0 = offset + '0';
        item_ptr = ((void *) item_ptr) + 1;
      }
      while (stride != (distance - byte_offset));
    }
  }
  else
  {
    if (adjustment == 2)
    {
      if (stride == 0x58)
      {
        cursor = (void *) gen_arru8_0048fbe0;
        distance = 4;
        increment = 0xf;
      }
      else
      {
        cursor = (void *) gen_arru8_0048fbd0;
        distance = 4;
        increment = 0xf;
      }
    }
    else
    {
      distance = 0;
      if (adjustment != 0)
        goto label_11;
      cursor = (void *) gen_arru8_0048fbd0;
      distance = 3;
      increment = 7;
    }
    item_ptr = (void *) frame.slot_6f;
    do
    {
      item_ptr->s8_0 = cursor[increment & frame.slot_308];
      item_ptr = ((void *) item_ptr) + (-1);
      frame.slot_308 = ((frame.slot_304 << 1) << ((~distance) & 0x1f)) | (frame.slot_308 >> distance);
      frame.slot_304 = frame.slot_304 >> distance;
    }
    while ((frame.slot_308 != 0) || (frame.slot_304 != 0));
    distance = ((u8 *) frame.slot_6f) - ((u8 *) item_ptr);
  }
  label_11:
  GT_STORE_P(frame.slot_4c , (void *) (frame.slot_6f + ((s32) (1 - distance))));

  increment = shift & 0xff;
  amount = 0;
  stride = (element_count != 0) + increment;
  if (((s32) distance) < ((s32) size))
  {
    amount = size - distance;
  }
  label_10:
  adjustment = (distance + amount) + stride;

  stride = 0;
  if (adjustment < ((s32) delta))
  {
    stride = delta - adjustment;
    if ((result & 4) == 0)
    {
      if ((result & 1) == 0)
      {
        if (stride != 0)
        {
          frame.slot_40 = shift;
          do
          {
            if (stride < 0x11)
            {
              adjustment = stride;
            }
            else
            {
              adjustment = 0x10;
            }
            byte_offset = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, gen_arru8_0048fbc0, adjustment);
            if (byte_offset == (-1))
            {
              return -1;
            }
            stride = stride - adjustment;
            object->s32_1c = byte_offset + object->s32_1c;
            shift = frame.slot_40;
          }
          while (stride != 0);
        }
        stride = 0;
      }
    }
    else
    {
      amount = amount + stride;
      stride = 0;
    }
  }
  object_ptr = (void *) (&frame.slot_2f8);
  if (element_count != 0)
  {
    frame.slot_2f8 = (u8) element_count;
    object_ptr = (void *) (&frame.slot_2f7);
  }
  aux_ptr = (void *) object_ptr;
  if (increment != 0)
  {
    object_ptr->u8_0 = (s8) (shift >> 8);
    aux_ptr = ((void *) object_ptr) + 1;
    if (increment != 1)
    {
      object_ptr->u8_1 = (s8) (shift >> 0x10);
      aux_ptr = ((void *) object_ptr) + 2;
    }
  }
  adjustment = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, &frame.slot_2f8, aux_ptr - ((u8 *) (&frame.slot_2f8)));
  if (adjustment == (-1))
  {
    return -1;
  }
  object->s32_1c = adjustment + object->s32_1c;
  if (amount != 0)
  {
    do
    {
      if (amount < 0x11)
      {
        adjustment = amount;
      }
      else
      {
        adjustment = 0x10;
      }
      byte_offset = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, gen_arru8_0048fbb0, adjustment);
      if (byte_offset == (-1))
      {
        return -1;
      }
      amount = amount - adjustment;
      object->s32_1c = byte_offset + object->s32_1c;
    }
    while (amount != 0);
  }
  if (distance != 0)
  {
    amount = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, GT_LOAD_P(s8, frame.slot_4c), distance);
    if (amount == (-1))
    {
      return -1;
    }
    object->s32_1c = amount + object->s32_1c;
  }
  if (stride == 0)
  {
    stride = object->s32_8;
  }
  else
  {
    do
    {
      if (stride < 0x11)
      {
        amount = stride;
      }
      else
      {
        amount = 0x10;
      }
      adjustment = GT_LOAD_FN(Vcall_00332358_1, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_10)(object, gen_arru8_0048fbc0, amount);
      if (adjustment == (-1))
      {
        return -1;
      }
      stride = stride - amount;
      object->s32_1c = adjustment + object->s32_1c;
    }
    while (stride != 0);
    stride = object->s32_8;
  }
  goto label_2;
  label_7:
  stride = GT_LOAD_FN(Vcall_00332358_2, GT_LOAD_P(Vtable_00332358_object, object->ptr_0)->ptr_8)(object, stride);

  if (stride == (-1))
  {
    return -1;
  }
  GT_STORE_P(frame.slot_48 , (void *) node_ptr);
  goto label_1;
}
/* gt-local-literal: compiler-generated switch jump table */
