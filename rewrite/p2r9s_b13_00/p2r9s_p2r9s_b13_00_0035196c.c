/* GT PSP EBOOT 0x0035196c - leaf helper */
#include "p2r9s_b13_00.h"
u32 p2r9s_p2r9s_b13_00_0035196c(u32 value, u32 value2, Arg2Object_312006 *object3)
{
  u32 word;
  u8 data_word;
  data_word = (u8) value2;
  switch (value)
  {
    case 0:
      word = 0x200;
      object3->u8_25 = data_word;
      break;

    case 1:
      word = 0x200;
      object3->u8_26 = data_word;
      break;

    case 2:
      word = 0x200;
      object3->u8_24 = data_word;
      break;

    case 3:
      word = 0x40;
      object3->u8_18 = data_word;
      break;

    case 4:
      word = 0x40;
      object3->u8_19 = data_word;
      break;

    case 5:
      word = 0x80;
      object3->u8_1c = data_word;
      break;

    case 6:
      word = 0x80;
      object3->u8_1d = data_word;
      break;

    case 7:

    case 0xc:
      word = 0;
      break;

    case 8:
      word = 4;
      object3->u8_a = data_word;
      break;

    case 9:
      word = 4;
      object3->u8_8 = data_word;
      break;

    case 10:
      word = 0x100;
      object3->u8_20 = data_word;
      break;

    case 0xb:
      word = 0x100;
      object3->u8_22 = data_word;
      break;

    case 0xd:
      word = 4;
      object3->u8_9 = data_word;
      break;

    case 0xe:
      word = 0x20;
      object3->u32_14 = (object3->u32_14 & 0xffffff83) | ((value2 & 0x1f) << 2);
      break;

    case 0xf:
      word = 0x20;
      object3->u8_15 = data_word;
      break;

    case 0x10:
      word = 0x20;
      object3->u8_16 = (s8) (((s32) value2) >> 4);
      break;

    case 0x11:
      word = 1;
      object3->u8_0 = data_word;
      break;

    case 0x12:
      word = 1;
      object3->u8_1 = data_word;
      break;

    case 0x13:
      word = 2;
      object3->u8_4 = data_word;
      break;

    case 0x14:
      word = 2;
      object3->u8_5 = data_word;
      break;

    case 0x15:
      object3->u8_2a = (s8) (value2 >> 0x10);
      word = 0x400;
      object3->u8_29 = (s8) (value2 >> 8);
      object3->u8_28 = data_word;
      break;

    default:
      word = 0;

  }

  return word;
}
/* gt-local-literal: compiler-generated switch jump table */
