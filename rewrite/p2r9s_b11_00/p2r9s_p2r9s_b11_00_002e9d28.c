/* GT PSP EBOOT 0x002e9d28 - leaf helper */
#include "p2r9s_b11_00.h"
s32 p2r9s_p2r9s_b11_00_002e9d28(s16 *object, s32 value2, s32 value3)
{
  Frame_002e9d28 frame;
  s16 word;
  s16 value;
  u8 data_word;
  s32 state;
  s32 offset;
  s32 result;
  void *aux_ptr;
  s32 delta;
  LocalView_p2r9s_b11_00_002e9d28_ptr *object_ptr;
  u32 distance;
  LocalView_p2r9s_b11_00_002e9d28_ptr2 *item_ptr;
  u32 stride;
  s16 *temp_ptr;
  s16 *call_ptr;
  s32 amount;
  LocalView_p2r9s_b11_00_002e9d28_tmp9 *node_ptr;
  s32 adjustment;
  void *cursor;
  s32 increment;
  FnPtr_002e9d28_gen_ptr_0053df60 field_value;
  increment = 0;
  frame.slot_48 = value3;
  if (0 < ((s32) gen_data_0053df4c))
  {
    cursor = 0;
    do
    {
      node_ptr = gen_data_0053df48 + cursor;
      if ((((u8) node_ptr->s8_38) != '\0') && (node_ptr->s8_3b == '\0'))
      {
        state = FUN_002e8f9c(node_ptr);
        if (state < 1)
        {
          node_ptr->u8_39 = 0;
        }
        else
        {
          node_ptr->u8_39 = 1;
          state = state >> 2;
          adjustment = value2;
          if (node_ptr->s32_60a4 != 0x1000)
          {
            adjustment = (((((s32) node_ptr->s16_60a6) + ((value2 + (-1)) * ((s32) node_ptr->s16_60a4))) + 0xfff) >> 0xc) + 1;
          }
          offset = FUN_002e8fa4(node_ptr, 0);
          if ((offset < (adjustment << 2)) || (node_ptr->s32_60a4 != 0x1000))
          {
            offset = 0;
            if (adjustment < 1)
            {
              data_word = 0 < adjustment;
              label_1:
              if (data_word)
              {
                FUN_2d65_00332018(gen_arru8_0053e040 + (offset * 2), 0, (adjustment - offset) * 4);
                adjustment = node_ptr->s32_60a4;
              }
              else
              {
                adjustment = node_ptr->s32_60a4;
              }

            }
            else
            {
              amount = 0;
              do
              {
                result = FUN_002e8fa4(node_ptr, amount);
                delta = adjustment - offset;
                if ((result >> 2) <= delta)
                {
                  delta = FUN_002e8fa4(node_ptr, amount);
                  delta = delta >> 2;
                }
                if (delta < 1)
                {
                  data_word = offset < adjustment;
                  goto label_1;
                }
                offset = offset + delta;
                aux_ptr = (void *) FUN_002e8fe4(node_ptr, amount);
                FUN_00375a88(gen_arru8_0053e040 + amount, aux_ptr, delta << 2);
                amount = offset * 4;
              }
              while (offset < adjustment);
              adjustment = node_ptr->s32_60a4;
            }
            temp_ptr = (void *) gen_arrs16_0053e040;
          }
          else
          {
            temp_ptr = (void *) FUN_002e8fd4(node_ptr);
            adjustment = 0x1000;
          }
          offset = value2;
          if (adjustment != 0x1000)
          {
            stride = (u32) node_ptr->s16_60a6;
            word = node_ptr->s16_60a4;
            item_ptr = (void *) gen_arru16_00542040;
            for (adjustment = value2; offset = ((s32) stride) >> 0xc, 0 < adjustment; adjustment = adjustment + (-1))
            {
              object_ptr = (LocalView_p2r9s_b11_00_002e9d28_ptr *) (((u8 *) temp_ptr) + ((offset * 2) * 2));
              distance = stride & 0xfff;
              stride = stride + ((s32) word);
              item_ptr->u16_0 = (s16) (((s32) ((((s32) object_ptr->s16_0) * (0x1000 - distance)) + (((s32) object_ptr->s16_4) * distance))) >> 0xc);
              item_ptr->u16_2 = (s16) (((s32) ((((s32) object_ptr->s16_2) * (0x1000 - distance)) + (((s32) object_ptr->s16_6) * distance))) >> 0xc);
              item_ptr = ((void *) item_ptr) + 4;
            }

            node_ptr->u16_60a6 = ((u16) stride) & 0xfff;
            temp_ptr = (void *) gen_arrs16_00542040;
          }
          field_value = (FnPtr_002e9d28_gen_ptr_0053df60) GT_LOAD_P(void, gen_ptr_0053df60);
          if ((field_value != 0) && ((stride = FUN_002dc968(node_ptr->u32_8), (stride & 1) != 0)))
          {
            field_value(node_ptr->u32_8, temp_ptr, value2);
          }
          word = node_ptr->s16_40;
          value = node_ptr->s16_42;
          object_ptr = (void *) object;
          adjustment = value2;
          if (frame.slot_48 == 0)
          {
            for (; 0 < adjustment; adjustment = adjustment + (-1))
            {
              call_ptr = (s16 *) (((u8 *) temp_ptr) + 2);
              amount = ((s32) object_ptr->s16_0) + ((((s32) (*temp_ptr)) * ((s32) word)) >> 0xc);
              if (amount < (-0x8000))
              {
                amount = -0x8000;
              }
              if (0x7fff < amount)
              {
                amount = 0x7fff;
              }
              object_ptr->s16_0 = (s16) amount;
              temp_ptr = (s16 *) (((u8 *) temp_ptr) + 4);
              amount = ((s32) object_ptr->s16_2) + ((((s32) (*call_ptr)) * ((s32) value)) >> 0xc);
              if (amount < (-0x8000))
              {
                amount = -0x8000;
              }
              if (0x7fff < amount)
              {
                amount = 0x7fff;
              }
              object_ptr->s16_2 = (s16) amount;
              object_ptr = (void *) (&object_ptr->s16_4);
            }

          }
          else
          {
            for (; 0 < adjustment; adjustment = adjustment + (-1))
            {
              call_ptr = (s16 *) (((u8 *) temp_ptr) + 2);
              object_ptr->s16_0 = (s16) ((((s32) (*temp_ptr)) * ((s32) word)) >> 0xc);
              temp_ptr = (s16 *) (((u8 *) temp_ptr) + 4);
              object_ptr->s16_2 = (s16) ((((s32) (*call_ptr)) * ((s32) value)) >> 0xc);
              object_ptr = (void *) (&object_ptr->s16_4);
            }

          }
          if (offset < state)
          {
            state = offset;
          }
          FUN_002e9010(node_ptr, state);
          frame.slot_48 = 0;
        }
      }
      increment = increment + 1;
      cursor = cursor + 0x60b0;
    }
    while (((s32) (((u32) increment))) < ((s32) gen_data_0053df4c));
  }
  return frame.slot_48;
}
