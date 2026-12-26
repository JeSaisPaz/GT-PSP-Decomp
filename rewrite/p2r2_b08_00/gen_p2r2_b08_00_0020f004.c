/* GT PSP EBOOT 0x0020f004 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020f004(Arg0Object_48c5d3 *value)
{
  u8 *value_bytes = (u8 *) value;
  u8 state;
  u32 status;
  s32 offset;
  u32 word;
  u32 data_word;
  LocalView_p2r2_b08_00_0020f004_ptr *object_ptr;
  u8 mode;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  u32 payload;
  u32 raw_value;
  u32 cell;
  u32 slot_value;
  u32 entry_value;
  u32 quantity;
  u32 number;
  s32 delta;
  void *aux_ptr;
  void *temp_ptr;
  s32 number_1;
  u8 *call_ptr;
  s32 flag;
  FUN_00330888(((void *) value) + 0x10);
  mode = value->u8_782;
  state = value->u8_1f7;
  if (state != '\0')
  {
    mode = '\0';
  }
  if ((value->u8_1f4 == '\0') || (mode != '\0'))
    goto label_1;
  call_ptr = ((void *) value) + 0x240;
  if (state == '\0')
  {
    label_2:
    offset = value->s32_1c0;

  }
  else
  {
    offset = FUN_002c8c20(call_ptr);
    if (offset == 0)
    {
      value->u32_1c0 = 0;
      value->u32_1c4 = 0;
      goto label_2;
    }
    offset = value->s32_1c0;
  }
  if ((offset == 0) && (value->s32_1c4 == 0))
  {
    value->u32_84 = 0;
    value->u32_98 = 0;
    FUN_0020e8ec(&value->u32_1cc);
    FUN_0020e8ec(&value->u32_1e0);
    FUN_0020e8fc(&value->u32_1e0);
    object_ptr = FUN_002c8ff8(call_ptr, 0, value->u32_1e0, 0);
    if (object_ptr == 0)
      goto label_1;
    FUN_0020eb60(value);
    token = object_ptr->u32_10;
    word = object_ptr->u32_4;
    field_value = object_ptr->u32_8;
    bits = object_ptr->u32_c;
    value->u32_78 = object_ptr->u32_0;
    value->u32_7c = word;
    value->u32_80 = field_value;
    value->u32_84 = bits;
    value->u32_88 = token;
    if (value->u8_18d == '\0')
    {
      value->u8_1f8 = 0;
    }
    value->s8_781 = state;
    value->u8_1f7 = 0;
  }
  else
  {
    bits = value->u32_1d4;
    word = value->u32_1cc;
    field_value = value->u32_1d0;
    token = value->u32_1d8;
    raw_value = value->u32_1dc;
    cell = value->u32_1e0;
    slot_value = value->u32_1e4;
    entry_value = value->u32_1e8;
    quantity = value->u32_1ec;
    number = value->u32_1f0;
    temp_ptr = &value->u32_1cc;
    aux_ptr = (Arg0Object_48c5d3 *) (value_bytes + 0x1e0);
    FUN_4202_0020e8fc(temp_ptr);
    offset = FUN_0020e9ec(temp_ptr, aux_ptr);
    if (offset == 0)
    {
      mode = value->u8_18d;
    }
    else
    {
      FUN_4202_0020e8fc(aux_ptr);
      mode = value->u8_18d;
    }
    if (mode == '\0')
    {
      delta = value->s32_80;
      label_3:
      data_word = value->u32_78;

    }
    else
    {
      offset = FUN_002c9284(call_ptr, value->u32_784);
      delta = value->s32_80;
      offset = offset - delta;
      if (offset < (-0x1776))
      {
        if (0xbbb < offset)
          goto label_4;
        value->u32_1e4 = slot_value;
        value->u32_1e0 = cell;
        value->u32_1e8 = entry_value;
        value->u32_1ec = quantity;
        value->u32_1f0 = number;
        value->u32_1cc = word;
        value->u32_1d0 = field_value;
        value->u32_1d4 = bits;
        value->u32_1d8 = token;
        value->u32_1dc = raw_value;
        goto label_3;
      }
      if (0xbbb < offset)
      {
        label_4:
        while (offset = FUN_0020e9ec(temp_ptr, aux_ptr), offset == 0)
        {
          FUN_4202_0020e8fc(temp_ptr);
        }


        FUN_4202_0020e8fc(aux_ptr);
        delta = value->s32_80;
        goto label_3;
      }
      data_word = value->u32_78;
    }
    value->u32_8c = data_word;
    value->u32_90 = value->u32_7c;
    value->s32_94 = delta;
    value->u32_98 = value->u32_84;
    value->u32_9c = value->u32_88;
    object_ptr = FUN_002c8ff8(call_ptr, 0, value->u32_1e0, 0);
    if (object_ptr != 0)
    {
      payload = object_ptr->u32_10;
      raw_word = object_ptr->u32_8;
      data_word = object_ptr->u32_0;
      code_word = object_ptr->u32_c;
      value->u32_7c = object_ptr->u32_4;
      value->u32_78 = data_word;
      value->u32_80 = raw_word;
      value->u32_84 = code_word;
      value->u32_88 = payload;
    }
    if (value->u32_84 < value->u32_1e0)
    {
      status = value->u32_1e0;
      if (value->u8_1fb == '\0')
      {
        value->u32_1d0 = field_value;
        value->u32_1cc = word;
        value->u32_1d4 = bits;
        value->u32_1d8 = token;
        value->u32_1dc = raw_value;
        value->u32_1e4 = slot_value;
        value->u32_1e8 = entry_value;
        value->u32_1ec = quantity;
        value->u32_1f0 = number;
        value->u32_1e0 = cell;
        status = cell;
      }
      if (status < value->u32_84)
      {
        do
        {
          while (offset = FUN_0020e9ec(temp_ptr, aux_ptr), offset == 0)
          {
            FUN_4202_0020e8fc(temp_ptr);
          }

          FUN_4202_0020e8fc(aux_ptr);
        }
        while (value->u32_1e0 < value->u32_84);
      }
    }
    FUN_00329be0();
  }
  value->u32_1c0 = value->u32_84;
  value->u32_1c4 = 0;
  value->u8_1f5 = 1;
  if ((value->u8_1fa == '\0') && ((flag = FUN_002c8e04(call_ptr), flag != 0)))
  {
    value->u8_780 = 1;
    value->u8_1fb = 1;
    value->u8_1fa = 1;
  }
  label_1:
  FUN_00330b24((Arg0Object_48c5d3 *) (value_bytes + 0x10));

  return;
}
