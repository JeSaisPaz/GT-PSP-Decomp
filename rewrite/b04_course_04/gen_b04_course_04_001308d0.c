/* GT PSP EBOOT 0x001308d0 - leaf helper */
#include "b04_course_04.h"
void gen_b04_course_04_001308d0(Arg0Object_2c81c7 *value, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  u32 result;
  u32 call_result;
  result = FUN_001323fc();
  call_result = FUN_9718_0013256c(result, ((u64) (u32) (value4) << 32) | (u32) (value3));
  switch (call_result)
  {
    case 0:
      break;

    case 1:
      value->u32_18 = value3;
      value->u32_1c = value4;
      break;

    case 2:
      value->u32_20 = value3;
      value->u32_24 = value4;
      FUN_0012fa64(value);
      return;

    case 3:
      value->u32_48 = value3;
      value->u32_4c = value4;
      FUN_0012fc5c(value);
      return;

    case 4:
      value->u32_d8 = value3;
      value->u32_dc = value4;
      FUN_0012ffb8(value);
      return;

    case 5:
      value->u32_e0 = value3;
      value->u32_e4 = value4;
      FUN_00130090(value);
      return;

    case 6:
      value->u32_28 = value3;
      value->u32_2c = value4;
      break;

    case 7:
      value->u32_78 = value3;
      value->u32_7c = value4;
      FUN_0012fb0c(value);
      return;

    case 8:
      value->u32_70 = value3;
      value->u32_74 = value4;
      break;

    case 9:
      value->u32_68 = value3;
      value->u32_6c = value4;
      break;

    case 10:
      value->u32_38 = value3;
      value->u32_3c = value4;
      FUN_0012f9d4(value);
      return;

    case 0xb:
      value->u32_40 = value3;
      value->u32_44 = value4;
      FUN_0012f8c4(value);
      FUN_0012ad70(value);
      return;

    case 0xc:
      value->u32_30 = value3;
      value->u32_34 = value4;
      break;

    case 0xd:
      value->u32_a0 = value3;
      value->u32_a4 = value4;
      break;

    case 0xe:
      value->u32_a8 = value3;
      value->u32_ac = value4;
      FUN_0012fbb4(value);
      return;

    case 0xf:
      value->u32_80 = value3;
      value->u32_84 = value4;
      break;

    case 0x10:
      value->u32_88 = value3;
      value->u32_8c = value4;
      break;

    case 0x11:
      value->u32_90 = value3;
      value->u32_94 = value4;
      break;

    case 0x12:
      value->u32_98 = value3;
      value->u32_9c = value4;
      break;

    case 0x13:
      value->u32_d0 = value3;
      value->u32_d4 = value4;
      break;

    case 0x14:
      value->u32_c8 = value3;
      value->u32_cc = value4;
      break;

    case 0x15:
      value->u32_b8 = value3;
      value->u32_bc = value4;
      break;

    case 0x16:
      value->u32_b0 = value3;
      value->u32_b4 = value4;
      break;

    case 0x17:
      value->u32_c0 = value3;
      value->u32_c4 = value4;
      break;

    case 0x18:
      value->u32_50 = value3;
      value->u32_54 = value4;
      FUN_0012feb0(value);
      return;

    case 0x19:
      value->u32_58 = value3;
      value->u32_5c = value4;
      break;

    case 0x1a:
      value->u32_60 = value3;
      value->u32_64 = value4;
      break;

    case 0x1b:
      value->u32_f0 = value3;
      value->u32_f4 = value4;
      FUN_001301a0(value);
      return;

    case 0x1c:
      value->u32_100 = value3;
      value->u32_104 = value4;
      break;

    case 0x1d:
      value->u32_e8 = value3;
      value->u32_ec = value4;
      break;

    case 0x1e:
      value->u32_f8 = value3;
      value->u32_fc = value4;
      break;

    case 0x1f:
      value->u8_15e = 1;
      break;

    default:
      goto label_1;

  }

  label_1:
  return;

}
