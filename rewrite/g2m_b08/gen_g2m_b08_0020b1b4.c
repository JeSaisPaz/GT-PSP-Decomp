/* GT PSP EBOOT 0x0020b1b4 - leaf helper */
#include "g2m_b08.h"
void gen_g2m_b08_0020b1b4(Arg0Object_c5f79a *object, u32 value2, u32 value3)
{
  s32 word;
  switch ((object->s32_60 & 0xffffffU) >> 0x14)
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
      FUN_0020b16c(object, value2);
      word = object->s32_0;
      break;

    case 0xc:
      FUN_0020b16c(object, value2);
      word = object->s32_0;
      label_1:
    GT_LOAD_FN(Vcall_0020b1b4_1, GT_LOAD_P(Vtable_0020b1b4_object, object->ptr_0)->ptr_1b4)(object);

      return;

    case 0xd:
      FUN_0020b16c(object, value2);
      word = object->s32_0;
      label_2:
    GT_LOAD_FN(Vcall_0020b1b4_1, GT_LOAD_P(Vtable_0020b1b4_object, object->ptr_0)->ptr_1b8)(object);

      return;

    case 0xe:
      FUN_0020b16c(object, value2);
      label_3:
    FUN_0020b0cc(object, 0, 0.0f);

      return;

    case 0xf:
      FUN_0020b16c(object, value2);
      label_4:
    FUN_0020b114(object, 0, 0.0f);

      return;

  }

  GT_LOAD_FN(Vcall_0020b1b4_1, GT_LOAD_P(Vtable_0020b1b4_object, object->ptr_0)->ptr_1b0)(object);
  return;
}
/* gt-local-literal: compiler-generated switch jump table */
