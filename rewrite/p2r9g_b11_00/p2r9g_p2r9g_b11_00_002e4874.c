/* GT PSP EBOOT 0x002e4874 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002e4874(void *value, s32 value2, void *value3)
{
  s16 word;
  LocalView_p2r9g_b11_00_002e4874_tmp *object_ptr;
  u32 data_word;
  s32 offset;
  s32 delta;
  s32 distance;
  u8 *gen_arrs16_004dc2a0_bytes = (u8 *) gen_arrs16_004dc2a0;
  distance = 0;
  object_ptr = 0;
  do
  {
    object_ptr = (LocalView_p2r9g_b11_00_002e4874_tmp *) ((__INTPTR_TYPE__) (value2 + (((s32) ((__INTPTR_TYPE__) (((void *) object_ptr) + distance))) * 4)));
    delta = (s32) object_ptr->s16_20;
    if (delta == 0)
    {
      label_1:
      ;

    }
    else
    {
      word = object_ptr->s16_1a;
      data_word = ((s32) object_ptr->s16_1e) + gt_fpu_trunc_w(GenMulF(*((float *) ((distance * 4) + value3)), gen_fdata_004b2148));
      object_ptr = (LocalView_p2r9g_b11_00_002e4874_tmp *) ((__INTPTR_TYPE__) (((object_ptr->s16_1c * 0x81) + (((s32) data_word) >> 5)) * 2));
      offset = ((((s32) (*((s16 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) gen_arrs16_004dc2a0_bytes + (u32) (__UINTPTR_TYPE__) object_ptr)))))) + (((s32) ((((s32) (*((s16 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) gen_arrs16_004dc2a2) + (u32) (__UINTPTR_TYPE__) object_ptr)))))) - ((s32) (*((s16 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) gen_arrs16_004dc2a0_bytes + (u32) (__UINTPTR_TYPE__) object_ptr))))))) * (data_word & 0x1f))) >> 5)) * delta) >> 0xc;
      object_ptr = (void *) FUN_9d48_002e29a0(value, (s32) word);
      switch (word)
      {
        case 0:

        case 1:

        case 0xc:

        case 0xd:

        case 0xe:

        case 0xf:

        case 0x12:

        case 0x13:

        case 0x14:

        case 0x15:

        case 0x18:

        case 0x19:

        case 0x1a:

        case 0x1b:

        case 0x1e:

        case 0x1f:

        case 0x20:

        case 0x21:
          goto label_1;

        case 2:

        case 3:

        case 4:

        case 6:

        case 7:

        case 0x10:

        case 0x16:

        case 0x1c:

        case 0x22:
          delta = (((offset + 0x1000) >> 1) - delta) + 0x1000;
          break;

        case 5:

        case 8:

        case 0xb:
          object_ptr = ((void *) object_ptr) + offset;
          goto label_2;

        case 9:

        case 10:

        case 0x11:

        case 0x17:

        case 0x1d:

        case 0x23:
          delta = FUN_002d586c((offset * 0xc00) >> 0xc);
          break;

        default:
          goto label_3;

      }

      object_ptr = (LocalView_p2r9g_b11_00_002e4874_tmp *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) object_ptr)) * delta) >> 0xc));
      label_2:
      FUN_1565_002e2920(value, (s32) word, object_ptr);

    }
    label_3:
    distance = distance + 1;

    if (3 < distance)
    {
      return;
    }
    object_ptr = (LocalView_p2r9g_b11_00_002e4874_tmp *) ((__INTPTR_TYPE__) (distance * 2));
  }
  while (1);
}
/* gt-local-literal: compiler-generated switch jump table */
