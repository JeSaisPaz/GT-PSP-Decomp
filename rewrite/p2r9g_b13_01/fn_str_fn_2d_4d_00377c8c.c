/* GT PSP EBOOT 0x00377c8c - leaf helper */
#include "p2r9g_b13_01.h"
void *fn_str_fn_2d_4d_00377c8c(s32 value, s32 value2, Arg2Object_30506e *object3, Arg3Object_44b24b *object4)
{
  s8 state;
  u8 *aux_ptr;
  u8 *cursor;
  void *scan_ptr;
  u8 *temp_ptr;
  s32 offset;
  u32 result;
  void *walk_ptr;
  void *offset_ptr;
  void *position_ptr;
  s8 *call_ptr;
  walk_ptr = 0;
  state = object3->s8_0;
  label_1:
  while (state != '\0')
  {
    if (state != '%')
      goto label_2;
    scan_ptr = (void *) ((__INTPTR_TYPE__) ((s32) object3->s8_1));
    call_ptr = &object3->s8_1;
    offset_ptr = walk_ptr;
    switch ((u32) ((__UINTPTR_TYPE__) scan_ptr))
    {
      case 0x25:
        if ((value2 - 1U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        offset_ptr = walk_ptr + 1;
        *((u8 *) (value + walk_ptr)) = 0x25;
        break;

      case 0x41:
        scan_ptr = (void *) ((__INTPTR_TYPE__) (object4->u32_18 * 4));
        if (0 < (*((s32 *) (((u32) ((__UINTPTR_TYPE__) gen_arrs32_00492f00)) + scan_ptr))))
      {
        if ((value2 - 1U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
        {
          return 0;
        }
        cursor = value + walk_ptr;
        offset = 0;
        while (1)
        {
          aux_ptr = (GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((s32) ((__INTPTR_TYPE__) gen_tbl_00492f1c)) + scan_ptr)))) + offset;
          offset = offset + 1;
          *cursor = *aux_ptr;
          scan_ptr = (void *) ((__INTPTR_TYPE__) (object4->u32_18 * 4));
          offset_ptr = offset_ptr + 1;
          if ((*((s32 *) (((u32) ((__UINTPTR_TYPE__) gen_arrs32_00492f00)) + scan_ptr))) <= offset)
            break;
          cursor = cursor + 1;
          if (((u32) offset) == ((u32) ((value2 - 1U) - ((s32) ((__INTPTR_TYPE__) walk_ptr)))))
          {
            return 0;
          }
        }

        break;
      }
        state = *call_ptr;
        goto label_3;

      case 0x42:
        scan_ptr = (void *) ((__INTPTR_TYPE__) (object4->u32_10 * 4));
        if (0 < (*((s32 *) (((u32) ((__UINTPTR_TYPE__) gen_arrs32_00492ea0)) + scan_ptr))))
      {
        if ((value2 - 1U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
        {
          return 0;
        }
        cursor = value + walk_ptr;
        offset = 0;
        while (1)
        {
          aux_ptr = (GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((s32) ((__INTPTR_TYPE__) gen_tbl_00492ed0)) + scan_ptr)))) + offset;
          offset = offset + 1;
          *cursor = *aux_ptr;
          scan_ptr = (void *) ((__INTPTR_TYPE__) (object4->u32_10 * 4));
          offset_ptr = offset_ptr + 1;
          if ((*((s32 *) (((u32) ((__UINTPTR_TYPE__) gen_arrs32_00492ea0)) + scan_ptr))) <= offset)
            break;
          cursor = cursor + 1;
          if (((u32) offset) == ((u32) ((value2 - 1U) - ((s32) ((__INTPTR_TYPE__) walk_ptr)))))
          {
            return 0;
          }
        }

        break;
      }
        state = *call_ptr;
        goto label_3;

      case 0x48:

      case 0x6b:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 0x6b)))
      {
        FUN_00333640(value + walk_ptr, gen_arru8_004b1fbc, object4->u32_8);
        offset_ptr = walk_ptr + 2;
      }
      else
      {
        FUN_00333640(value + walk_ptr, gen_str_004b1fc0, object4->u32_8);
        offset_ptr = walk_ptr + 2;
      }
        break;

      case 0x49:

      case 0x6c:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        offset = object4->u32_8;
        if ((offset == 0) || (offset == 0xc))
      {
        offset_ptr = walk_ptr + 2;
        ((u8 *) (value + walk_ptr))[1] = 0x32;
        *((u8 *) (value + walk_ptr)) = 0x31;
        break;
      }
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 0x49)))
      {
        temp_ptr = (void *) gen_arru8_004b1fb4;
      }
      else
      {
        temp_ptr = (void *) gen_arru8_004b1fbc;
      }
        FUN_1533_00333640(value + walk_ptr, temp_ptr, offset + (((((offset / 6) + (offset >> 0x1f)) >> 1) - (offset >> 0x1f)) * (-0xc)));
        state = *call_ptr;
        walk_ptr = walk_ptr + 2;
        goto label_3;

      case 0x4d:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        result = object4->u32_4;
        goto label_4;

      case 0x53:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        result = object4->u32_0;
        label_4:
      FUN_1533_00333640(value + walk_ptr, gen_str_004b1fc0, result);

        offset_ptr = walk_ptr + 2;
        break;

      case 0x55:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        FUN_1533_00333640(value + walk_ptr, gen_str_004b1fc0, ((object4->u32_1c - object4->u32_18) + 7) / 7);
        offset_ptr = walk_ptr + 2;
        break;

      case 0x57:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        scan_ptr = (void *) ((__INTPTR_TYPE__) 6);
        if (object4->u32_18 != 0)
      {
        scan_ptr = (void *) (GT_LOAD_P(void, object4->voidptr_18) + (-1));
      }
        FUN_1533_00333640(value + walk_ptr, gen_str_004b1fc0, ((s32) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, object4->voidptr_1c)) - ((u8 *) scan_ptr)) + 7))) / 7);
        offset_ptr = walk_ptr + 2;
        break;

      case 0x58:
        if ((value2 - 8U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        FUN_f895_00333640(value + walk_ptr, gen_str_004b1fe4, object4->u32_8, object4->u32_4, object4->u32_0);
        offset_ptr = walk_ptr + 8;
        break;

      case 0x59:
        if ((value2 - 4U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        FUN_1533_00333640(value + walk_ptr, gen_arru8_004b1ff8, object4->u32_14 + 0x76c);
        offset_ptr = walk_ptr + 4;
        break;

      case 0x5a:
        if (((s32) object4->u32_20) < 0)
      {
        state = *call_ptr;
      }
      else
      {
        FUN_0037a8c8();
        scan_ptr = (void *) FUN_00331f60((void *) GT_LOAD_P(u8, gen_tbl_004dd238[object4->u32_20]));
        if (scan_ptr != 0)
        {
          cursor = value + walk_ptr;
          if ((value2 - 1U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
          {
            label_5:
            FUN_0037a8d0();

            return 0;
          }
          offset = 0;
          while (1)
          {
            offset_ptr = offset_ptr + 1;
            aux_ptr = (void *) (GT_LOAD_P(u8, gen_tbl_004dd238[object4->u32_20]) + offset);
            offset = offset + 1;
            *cursor = *aux_ptr;
            if (((u32) ((__UINTPTR_TYPE__) scan_ptr)) == ((u32) offset))
              break;
            cursor = cursor + 1;
            if (((u32) offset) == ((u32) ((value2 - 1U) - ((s32) ((__INTPTR_TYPE__) walk_ptr)))))
              goto label_5;
          }

        }
        FUN_af41_0037a8d0();
        state = *call_ptr;
        walk_ptr = offset_ptr;
      }
        goto label_3;

      case 0x61:
        cursor = value + walk_ptr;
        scan_ptr = 0;
        do
      {
        if ((value2 - 1U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
        {
          return 0;
        }
        walk_ptr = walk_ptr + 1;
        aux_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, gen_tbl_00492f1c[object4->u32_18]))) + scan_ptr;
        scan_ptr = scan_ptr + 1;
        *cursor = *aux_ptr;
        cursor = cursor + 1;
      }
      while (scan_ptr != ((void *) ((__INTPTR_TYPE__) 3)));
        state = *call_ptr;
        goto label_3;

      case 0x62:

      case 0x68:
        cursor = value + walk_ptr;
        scan_ptr = 0;
        do
      {
        if ((value2 - 1U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
        {
          return 0;
        }
        walk_ptr = walk_ptr + 1;
        aux_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, gen_tbl_00492ed0[object4->u32_10]))) + scan_ptr;
        scan_ptr = scan_ptr + 1;
        *cursor = *aux_ptr;
        cursor = cursor + 1;
      }
      while (scan_ptr != ((void *) ((__INTPTR_TYPE__) 3)));
        state = *call_ptr;
        goto label_3;

      case 99:
        cursor = value + walk_ptr;
        if ((value2 - 0x18U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        scan_ptr = 0;
        do
      {
        offset_ptr = walk_ptr;
        walk_ptr = offset_ptr + 1;
        aux_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, gen_tbl_00492f1c[object4->u32_18])) + (u32) (__UINTPTR_TYPE__) scan_ptr)));
        scan_ptr = scan_ptr + 1;
        *cursor = *aux_ptr;
        cursor = cursor + 1;
      }
      while (scan_ptr != ((void *) ((__INTPTR_TYPE__) 3)));
        scan_ptr = offset_ptr + 2;
        *((u8 *) (value + walk_ptr)) = 0x20;
        cursor = value + scan_ptr;
        offset = 0;
        do
      {
        position_ptr = scan_ptr;
        scan_ptr = position_ptr + 1;
        aux_ptr = (void *) (GT_LOAD_P(u8, gen_tbl_00492ed0[object4->u32_10]) + offset);
        offset = offset + 1;
        *cursor = *aux_ptr;
        cursor = cursor + 1;
      }
      while (offset != 3);
        FUN_72e6_00333640(value + scan_ptr, gen_str_004b1f94, object4->u32_c, object4->u32_8, object4->u32_4, object4->u32_0, object4->u32_14 + 0x76c);
        offset_ptr = position_ptr + 0x12;
        break;

      case 100:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        FUN_1533_00333640(value + walk_ptr, gen_arru8_004b1fb4, object4->u32_c);
        offset_ptr = walk_ptr + 2;
        break;

      case 0x65:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        FUN_1533_00333640(value + walk_ptr, gen_arru8_004b1fbc, object4->u32_c);
        offset_ptr = walk_ptr + 2;
        break;

      case 0x6a:
        if ((value2 - 3U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        FUN_1533_00333640(value + walk_ptr, gen_arru8_004b1fc8, object4->u32_1c + 1);
        offset_ptr = walk_ptr + 3;
        break;

      case 0x6d:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        FUN_1533_00333640(value + walk_ptr, gen_arru8_004b1fb4, object4->u32_10 + 1);
        offset_ptr = walk_ptr + 2;
        break;

      case 0x70:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        if (((s32) object4->u32_8) < 0xc)
      {
        *((u8 *) (value + walk_ptr)) = 0x41;
        offset_ptr = walk_ptr + 2;
        *((u8 *) ((value + walk_ptr) + 1)) = 0x4d;
      }
      else
      {
        *((u8 *) (value + walk_ptr)) = 0x50;
        offset_ptr = walk_ptr + 2;
        *((u8 *) ((value + walk_ptr) + 1)) = 0x4d;
      }
        break;

      case 0x77:
        if ((value2 - 1U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        FUN_1533_00333640(value + walk_ptr, gen_str_004b1fd0, object4->u32_18);
        offset_ptr = walk_ptr + 1;
        break;

      case 0x78:
        cursor = value + walk_ptr;
        if ((value2 - 0xfU) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        scan_ptr = 0;
        do
      {
        offset_ptr = walk_ptr;
        walk_ptr = offset_ptr + 1;
        aux_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, gen_tbl_00492f1c[object4->u32_18])) + (u32) (__UINTPTR_TYPE__) scan_ptr)));
        scan_ptr = scan_ptr + 1;
        *cursor = *aux_ptr;
        cursor = cursor + 1;
      }
      while (scan_ptr != ((void *) ((__INTPTR_TYPE__) 3)));
        scan_ptr = offset_ptr + 2;
        *((u8 *) (value + walk_ptr)) = 0x20;
        cursor = value + scan_ptr;
        offset = 0;
        do
      {
        position_ptr = scan_ptr;
        scan_ptr = position_ptr + 1;
        aux_ptr = (void *) (GT_LOAD_P(u8, gen_tbl_00492ed0[object4->u32_10]) + offset);
        offset = offset + 1;
        *cursor = *aux_ptr;
        cursor = cursor + 1;
      }
      while (offset != 3);
        FUN_ca7c_00333640(value + scan_ptr, gen_str_004b1fd8, object4->u32_c, object4->u32_14 + 0x76c);
        offset_ptr = position_ptr + 9;
        break;

      case 0x79:
        if ((value2 - 2U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        return 0;
      }
        FUN_1533_00333640(value + walk_ptr, gen_str_004b1fc0, GenSrem(GenSrem((s32) object4->u32_14, 100) + 100, 100));
        state = *call_ptr;
        walk_ptr = walk_ptr + 2;
        goto label_3;

    }

    state = *call_ptr;
    walk_ptr = offset_ptr;
    label_3:
    object3 = ((void *) object3) + 2;

    if (state == '\0')
      break;
    state = object3->s8_0;
  }


  *((u8 *) (walk_ptr + value)) = 0;
  return walk_ptr;
  label_2:
  if ((value2 - 1U) <= ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
  {
    return 0;
  }

  *((s8 *) (value + walk_ptr)) = state;
  object3 = (void *) (&object3->s8_1);
  state = object3->s8_0;
  walk_ptr = walk_ptr + 1;
  goto label_1;
}
/* gt-local-literal: compiler-generated switch jump table */
