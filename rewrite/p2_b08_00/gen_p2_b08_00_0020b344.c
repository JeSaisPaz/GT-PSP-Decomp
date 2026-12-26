/* GT PSP EBOOT 0x0020b344 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020b344(Arg0Object_6d81ca *object, u32 value2, u32 value3)
{
  s32 word;
  switch (object->u8_63 & 0xf)
  {
    default:
      return;

    case 1:
      FUN_0020b0bc(object, value2, value3);
      word = object->s32_0;
      break;

    case 2:
      FUN_0020b0bc(object, value2, value3);
      word = object->s32_0;
      goto label_1;

    case 3:
      FUN_0020b0bc(object, value2, value3);
      word = object->s32_0;
      goto label_2;

    case 4:
      FUN_0020b0bc(object, value2, value3);
      goto label_3;

    case 5:
      FUN_0020b0bc(object, value2, value3);
      goto label_4;

    case 6:
      FUN_0020b15c(object, value2, value3);
      word = object->s32_0;
      break;

    case 7:
      FUN_0020b15c(object, value2, value3);
      word = object->s32_0;
      goto label_1;

    case 8:
      FUN_0020b15c(object, value2, value3);
      word = object->s32_0;
      goto label_2;

    case 9:
      FUN_0020b15c(object, value2, value3);
      goto label_3;

    case 10:
      FUN_0020b15c(object, value2, value3);
      goto label_4;

    case 0xb:
      FUN_73c9_0020b16c(object, value2);
      word = object->s32_0;
      break;

    case 0xc:
      FUN_73c9_0020b16c(object, value2);
      word = object->s32_0;
      label_1:
    GT_LOAD_FN(Vcall_0020b344_1, GT_LOAD_P(Vtable_0020b344_object, object->ptr_0)->ptr_1b4)(object);

      return;

    case 0xd:
      FUN_73c9_0020b16c(object, value2);
      word = object->s32_0;
      label_2:
    GT_LOAD_FN(Vcall_0020b344_1, GT_LOAD_P(Vtable_0020b344_object, object->ptr_0)->ptr_1b8)(object);

      return;

    case 0xe:
      FUN_73c9_0020b16c(object, value2);
      label_3:
    FUN_73c9_0020b0cc(object, 0, 0.0f);

      return;

    case 0xf:
      FUN_73c9_0020b16c(object, value2);
      label_4:
    FUN_73c9_0020b114(object, 0, 0.0f);

      return;

  }

  GT_LOAD_FN(Vcall_0020b344_1, GT_LOAD_P(Vtable_0020b344_object, object->ptr_0)->ptr_1b0)(object);
  return;
}
