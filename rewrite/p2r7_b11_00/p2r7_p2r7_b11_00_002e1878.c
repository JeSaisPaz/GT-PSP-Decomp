/* GT PSP EBOOT 0x002e1878 - leaf helper */
#include "p2r7_b11_00.h"
u32 p2r7_p2r7_b11_00_002e1878(Arg0Object_9e03ab *value, u32 value2)
{
  Frame_002e1878 frame;
  s16 word;
  s8 data_word;
  s32 state;
  u32 status;
  u16 field_value;
  state = GT_LOAD_FN(Vcall_002e1878_1, value->ptr_34)(value, value2);
  status = GT_LOAD_FN(Vcall_002e1878_1, value->ptr_34)(value, 0);
  if ((value->s8_88 <= state) && (state <= value->s8_89))
  {
    FUN_0670_002dccd8(GT_LOAD_P(LocalView_p2r7_b11_00_NestedView_002e1878_2, GT_LOAD_P(LocalView_p2r7_b11_00_NestedView_002e1878_1, value->ptr_10)->ptr_10)->u32_8, (((value2 | 0xb0) << 0x10) | (state << 8)) | status);
  }
  frame.slot_5c = value2;
  switch (state)
  {
    case 0:
      word = value->s16_1a;
      frame.slot_60 = 0xd;
      frame.slot_54 = status;
      goto label_1;

    case 1:

    case 2:

    case 3:

    case 4:

    case 5:

    case 8:

    case 9:

    case 0xc:

    case 0xd:

    case 0xe:

    case 0xf:

    case 0x10:

    case 0x11:

    case 0x12:

    case 0x13:

    case 0x14:

    case 0x15:

    case 0x16:

    case 0x17:

    case 0x18:

    case 0x19:

    case 0x1a:

    case 0x1b:

    case 0x1c:

    case 0x1d:

    case 0x1e:

    case 0x1f:

    case 0x20:

    case 0x21:

    case 0x22:

    case 0x23:

    case 0x24:

    case 0x25:

    case 0x26:

    case 0x27:

    case 0x28:

    case 0x29:

    case 0x2a:

    case 0x2b:

    case 0x2c:

    case 0x2d:

    case 0x2e:

    case 0x2f:

    case 0x30:

    case 0x31:

    case 0x32:

    case 0x33:

    case 0x34:

    case 0x35:

    case 0x36:

    case 0x37:

    case 0x38:

    case 0x39:

    case 0x3a:

    case 0x3b:

    case 0x3c:

    case 0x3d:

    case 0x3e:

    case 0x3f:

    case 0x41:

    case 0x42:

    case 0x43:

    case 0x44:

    case 0x45:

    case 0x46:

    case 0x47:

    case 0x48:

    case 0x49:

    case 0x4a:

    case 0x4b:

    case 0x4c:

    case 0x4d:

    case 0x4e:

    case 0x4f:

    case 0x50:

    case 0x51:

    case 0x52:

    case 0x53:

    case 0x54:

    case 0x55:

    case 0x56:

    case 0x57:

    case 0x58:

    case 0x59:

    case 0x5a:

    case 0x5b:

    case 0x5c:

    case 0x5d:

    case 0x5e:

    case 0x5f:

    case 0x62:

    case 100:

    case 0x65:

    case 0x66:

    case 0x67:

    case 0x68:

    case 0x69:

    case 0x6a:

    case 0x6b:

    case 0x6c:

    case 0x6d:

    case 0x6e:

    case 0x6f:

    case 0x70:

    case 0x71:

    case 0x72:

    case 0x73:

    case 0x74:

    case 0x75:

    case 0x76:

    case 0x77:

    case 0x7a:

    case 0x7c:

    case 0x7d:
      break;

    case 6:
      *((s8 *) (((u8 *) (((void *) value) + value2)) + 0x5c)) = (s8) status;
      break;

    case 7:
      word = value->s16_1a;
      frame.slot_58 = 2;
      goto label_2;

    case 10:
      word = value->s16_1a;
      frame.slot_58 = 4;
      goto label_2;

    case 0xb:
      word = value->s16_1a;
      frame.slot_58 = 3;
      label_2:
    frame.slot_60 = 0xd;

      state = (s32) word;
      frame.slot_54 = status;
      label_3:
    FUN_b4cc_002e45e8(state, &frame.slot_60);

      break;

    case 0x40:
      field_value = value->u16_58;
      if (((s32) status) < 0x40)
    {
      if (((((s32) ((u32) field_value)) >> (value2 & 0x1f)) & 1U) != 0)
      {
        frame.slot_60 = 7;
        frame.slot_58 = 0;
        FUN_002e45e8((s32) value->s16_1a, &frame.slot_60);
        field_value = value->u16_58;
      }
      value->u16_58 = (~((u16) (1 << (value2 & 0x1f)))) & field_value;
    }
    else
    {
      value->u16_58 = field_value | ((u16) (1 << (value2 & 0x1f)));
    }
      break;

    case 0x60:
      data_word = (*((s8 *) (((u8 *) (((void *) value) + value2)) + 0x5c))) + '\x01';
      goto label_4;

    case 0x61:
      data_word = (*((s8 *) (((u8 *) (((void *) value) + value2)) + 0x5c))) + (-1);
      label_4:
    *((s8 *) (((u8 *) (((void *) value) + value2)) + 0x5c)) = data_word;

      break;

    case 99:
      if (status == 0x16)
    {
      FUN_0670_002dccd8(GT_LOAD_P(LocalView_p2r7_b11_00_NestedView_002e1878_2, GT_LOAD_P(LocalView_p2r7_b11_00_NestedView_002e1878_1, value->ptr_10)->ptr_10)->u32_8, *(((u8 *) (((void *) value) + value2)) + 0x5c));
      return 1;
    }
      if (((s32) status) < 0x17)
    {
      if (status == 0x14)
      {
        fn_sgxseq_8cdc_002df678(value, *(((u8 *) (((void *) value) + value2)) + 0x5c));
        return 1;
      }
      return 1;
    }
      if (status != 0x1e)
    {
      return 1;
    }
      state = fn_sgxseq_002df708(value);
      if (state == 0)
    {
      return 0;
    }
      return 1;

    case 0x78:
      word = value->s16_1a;
      frame.slot_60 = 10;
      goto label_5;

    case 0x79:
      word = value->s16_1a;
      frame.slot_60 = 0xe;
      label_5:
    state = (s32) word;

      goto label_3;

    case 0x7b:
      word = value->s16_1a;
      frame.slot_60 = 7;
      label_1:
    state = (s32) word;

      frame.slot_58 = 0;
      goto label_3;

    case 0x7e:
      field_value = value->u16_56 | ((u16) (1 << (value2 & 0x1f)));
      goto label_6;

    case 0x7f:
      field_value = value->u16_56 & (~((u16) (1 << (value2 & 0x1f))));
      label_6:
    value->u16_56 = field_value;

      break;

    default:
      goto label_7;

  }

  label_7:
  return 1;

}
