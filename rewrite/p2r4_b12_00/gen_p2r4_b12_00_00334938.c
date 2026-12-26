/* GT PSP EBOOT 0x00334938 - leaf helper */
#include "p2r4_b12_00.h"
s32 gen_p2r4_b12_00_00334938(Arg0Object_ea898f *object)
{
  s32 state;
  if (((u8) GT_LOAD_P(LocalView_p2r4_b12_00_NestedView_00334938_1, object->ptr_8)->s8_0) == '\0')
  {
    return -1;
  }
  state = FUN_00316c1c(&object->ptr_8);
  if (state != 0x5c)
  {
    return state;
  }
  state = 0x5c;
  if (GT_LOAD_P(LocalView_p2r4_b12_00_NestedView_00334938_2, object->ptr_0)->s8_c == '\0')
  {
    return 0x5c;
  }
  switch (((u8) GT_LOAD_P(LocalView_p2r4_b12_00_NestedView_00334938_1, object->ptr_8)->s8_0))
  {
    case 0x30:
      state = 0;
      break;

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

    case 0x40:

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

    case 0x60:

    case 99:

    case 100:

    case 0x65:

    case 0x67:

    case 0x68:

    case 0x69:

    case 0x6a:

    case 0x6b:

    case 0x6c:

    case 0x6d:

    case 0x6f:

    case 0x70:

    case 0x71:

    case 0x73:

    case 0x75:
      return 0x5c;

    case 0x61:
      state = 7;
      break;

    case 0x62:
      state = 8;
      break;

    case 0x66:
      state = 0xc;
      break;

    case 0x6e:
      state = 10;
      break;

    case 0x72:
      state = 0xd;
      break;

    case 0x74:
      state = 9;
      break;

    case 0x76:
      state = 0xb;
      break;

    default:
      goto label_1;

  }

  GT_STORE_P(object->ptr_8 , (LocalView_p2r4_b12_00_NestedView_00334938_1 *) (((void *) GT_LOAD_P(LocalView_p2r4_b12_00_NestedView_00334938_1, object->ptr_8)) + 1));
  label_1:
  return state;

}
