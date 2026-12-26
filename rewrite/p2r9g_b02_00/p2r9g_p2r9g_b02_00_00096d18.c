/* GT PSP EBOOT 0x00096d18 - leaf helper */
#include "p2r9g_b02_00.h"
#include "../include/gt_fpu.h"
u32 p2r9g_p2r9g_b02_00_00096d18(Arg0Object_bd5840 *value, s32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  (void) value3;
  (void) value4;
  s8 word;
  u8 result;
  s32 state;
  u32 data_word;
  float value_f;
  LocalView_p2r9g_b02_00_00096d18_tmp4 *object_ptr;
  LocalView_p2r9g_b02_00_00096d18_ptr *item_ptr;
  u32 call_result;
  float scale_f;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00096d18_tmp4, value->ptr_4);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00096d18_ptr, object_ptr->ptr_b04);
  if (item_ptr == 0)
    goto label_1;
  switch (value2)
  {
    case 0:
      scale_f = (float) GT_LOAD_FN(Vcall_00096d18_1, GT_LOAD_P(Vtable_00096d18_ptr, item_ptr->ptr_0)->ptr_64)(item_ptr);
      if (scale_f <= 0.1f)
    {
      value_f = GenBitsF32((u32) 0);
    }
    else
    {
      value_f = GenBitsF32((u32) 1);
    }
      break;

    case 1:

    case 2:

    case 3:

    case 4:
      value_f = GT_LOAD_FN(Vcall_00096d18_2_f, GT_LOAD_P(Vtable_00096d18_ptr, item_ptr->ptr_0)->ptr_a4)(item_ptr, value2 + (-1), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4))), gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4)))) + 0xb04))), value5, value6, fvalue7);
      FUN_0034f844(value_f);
      value_f = GenBitsF32((u32) 0);
      break;

    case 5:
      value_f = GT_LOAD_FN(Vcall_00096d18_3_f, GT_LOAD_P(Vtable_00096d18_ptr, item_ptr->ptr_0)->ptr_5c)(item_ptr);
      FUN_0034f844(value_f);
      value_f = GenBitsF32((u32) 0);
      break;

    case 6:
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      value2 = 0;
      goto label_2;

    case 7:
      value_f = GenBitsF32((u32) object_ptr->u32_74);
      break;

    case 8:
      scale_f = (float) GT_LOAD_FN(Vcall_00096d18_1, GT_LOAD_P(Vtable_00096d18_ptr, item_ptr->ptr_0)->ptr_60)(item_ptr);
      FUN_00351fb0(GenMulF(scale_f, 57.295776f));
      value_f = GenBitsF32((u32) 0);
      break;

    case 9:
      FUN_003526bc(((void *) object_ptr) + 0x8a0);
      value_f = GenBitsF32((u32) 0);
      break;

    case 10:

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

    case 0x28:

    case 0x29:

    case 0x2e:

    case 0x30:

    case 0x31:

    case 0x32:

    case 0x33:

    case 0x36:

    case 0x37:

    case 0x3a:

    case 0x3b:

    case 0x3d:

    default:
      if (0xf < (value2 - 0x14U))
    {
      return 0;
    }
      FUN_003526bc(((u8 *) (((void *) object_ptr) + ((s32) ((value2 - 0x14U) * 0x40)))) + 0x4a0);
      label_1:
    value_f = GenBitsF32((u32) 0);

      break;

    case 0xb:

    case 0xc:

    case 0xd:

    case 0xe:
      value_f = GenBitsF32((u32) 0);
      if (GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00096d18_1, object_ptr->ptr_58) != 0)
    {
      value_f = GenBitsF32((u32) GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00096d18_1, object_ptr->ptr_58)->u32_10);
    }
      FUN_00096b88(item_ptr, value2 + (-0xb), gt_fpu_bits(value_f));
      value_f = GenBitsF32((u32) 0);
      break;

    case 0xf:

    case 0x10:

    case 0x11:

    case 0x12:
      call_result = value2 - 0xf;
      object_ptr = (LocalView_p2r9g_b02_00_00096d18_tmp4 *) (((u8 *) (((void *) object_ptr) + ((s32) (call_result * 0xd4)))) + 0x70);
      FUN_00095d84(item_ptr, call_result);
      if ((call_result & 1) != 0)
    {
      FUN_0035206c(180.0f);
    }
      object_ptr->u8_d8 = 1;
      FUN_00352a00(3);
      FUN_003528dc(((void *) object_ptr) + 0x94);
      FUN_003526bc(((void *) object_ptr) + 0x14);
      FUN_00352a00(0);
      value_f = GenBitsF32((u32) 0);
      break;

    case 0x24:

    case 0x25:

    case 0x26:

    case 0x27:
      object_ptr = ((void *) object_ptr) + (value2 * 0xd4);
      word = *((s8 *) (((u8 *) object_ptr) + (-0x1c86)));
      state = FUN_003547ec();
      data_word = 2;
      if ((state == 2) == ((u8) word))
    {
      data_word = 1;
    }
      value_f = GenBitsF32((u32) 0);
      *((u32 *) (((u8 *) object_ptr) + (-0x1c8c))) = data_word;
      *(((u8 *) object_ptr) + (-0x1c87)) = 1;
      break;

    case 0x2a:

    case 0x2b:

    case 0x2c:

    case 0x2d:
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      value2 = value2 + (-0x2a);
      label_2:
    value_f = GT_LOAD_FN(Vcall_00096d18_2_f, GT_LOAD_P(Vtable_00096d18_ptr, item_ptr->ptr_0)->ptr_9c)(item_ptr, value2, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4))), 0, 0, 0, 0.0f);

      FUN_0034f844(value_f);
      value_f = GenBitsF32((u32) 0);
      break;

    case 0x2f:

    case 0x3c:

    case 0x3e:

    case 0x3f:

    case 0x40:

    case 0x41:

    case 0x42:
      goto label_1;

    case 0x34:

    case 0x35:
      if (value2 == 0x34)
    {
      value_f = GT_LOAD_FN(Vcall_00096d18_3, GT_LOAD_P(Vtable_00096d18_ptr, item_ptr->ptr_0)->ptr_68)(item_ptr);
    }
    else
    {
      value_f = GT_LOAD_FN(Vcall_00096d18_3, GT_LOAD_P(Vtable_00096d18_ptr, item_ptr->ptr_0)->ptr_6c)(item_ptr);
    }
      goto label_3;

    case 0x38:

    case 0x39:
      value_f = GT_LOAD_FN(Vcall_00096d18_2_f, GT_LOAD_P(Vtable_00096d18_ptr, item_ptr->ptr_0)->ptr_74)(item_ptr, value2 + (-0x38), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4))), gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4)))) + 0xb04))), value5, value6, fvalue7);
      label_3:
    FUN_0034f844(value_f);

      value_f = GenBitsF32((u32) 0);
      break;

    case 0x43:

    case 0x44:

    case 0x45:
      item_ptr = (void *) ((((u8 *) object_ptr) + (value2 * 0xa4)) + (-0x21fc));
      if (((s8) item_ptr->s32_28) == '\0')
    {
      return 0;
    }
      FUN_00352128(gt_fpu_from_bits(item_ptr->s32_4c));
      FUN_e041_0035206c(gt_fpu_from_bits(item_ptr->s32_50));
      object_ptr = (LocalView_p2r9g_b02_00_00096d18_tmp4 *) GT_LOAD_P(LocalView_p2r9g_b02_00_00096d18_tmp4, GT_LOAD_P(LocalView_p2r9g_b02_00_00096d18_tmp4, value->ptr_4)->ptr_68);
      if (object_ptr != 0)
    {
      FUN_002f4590(object_ptr, (LocalView_p2r9g_b02_00_00096d18_ptr *) (((u8 *) item_ptr) + 88), item_ptr->s32_4);
      FUN_003529a0();
      FUN_1eba_003528dc((LocalView_p2r9g_b02_00_00096d18_ptr *) (((u8 *) item_ptr) + 88));
      result = FUN_002f4750(GT_LOAD_P(LocalView_p2r9g_b02_00_00096d18_tmp4, GT_LOAD_P(LocalView_p2r9g_b02_00_00096d18_tmp4, value->ptr_4)->ptr_68)->s32_38 + (((s32) ((__INTPTR_TYPE__) item_ptr->s32_0)) * 0x30));
      item_ptr->u8_54 = result;
      FUN_00352940();
      if (((s8) item_ptr->s32_54) == '\0')
      {
        return 1;
      }
      return 0;
    }
      goto label_1;

  }

  return gt_fpu_bits(value_f);
}
/* gt-local-literal: compiler-generated switch jump table */
