/* GT PSP EBOOT 0x002d84e0 - leaf helper */
#include "p2r9s_b11_00.h"
u32 fn_str_nametoreq_002d84e0(u32 value, s8 *object2, u32 *object3, u32 *object4, u32 *object5)
{
  Frame_002d84e0 frame;
  u16 word;
  LocalView_p2r9s_b11_00_002d84e0_tmp *object_ptr;
  u32 data_word;
  u32 field_value;
  s32 state;
  s32 offset;
  s32 delta;
  LocalView_p2r9s_b11_00_002d84e0_tmp7 *item_ptr;
  s32 distance;
  LocalView_p2r9s_b11_00_002d84e0_tmp9 *node_ptr;
  LocalView_p2r9s_b11_00_002d84e0_ptr *record_ptr;
  frame.slot_34 = 0;
  if ((object2 == 0) || ((*object2) == '\0'))
  {
    frame.slot_34 = 0;
  }
  else
  {
    object_ptr = (void *) FUN_002d81cc(value);
    if (((object_ptr != 0) && ((object_ptr = (void *) fn_sgxres_002d7278(value, gen_str_0048ceec), object_ptr != 0))) && (object_ptr->s32_3c != 0))
    {
      if (object3 != 0)
      {
        *object3 = 0xffffffff;
      }
      if (object4 != 0)
      {
        *object4 = 0;
      }
      if (object5 != 0)
      {
        *object5 = 0;
      }
      state = object_ptr->s32_40 + (-1);
      distance = 0;
      if ((-1) < state)
      {
        offset = state;
        label_1:
        delta = distance + (state >> 1);

        node_ptr = (LocalView_p2r9s_b11_00_002d84e0_tmp9 *) ((__INTPTR_TYPE__) (delta * 8));
        item_ptr = (LocalView_p2r9s_b11_00_002d84e0_tmp7 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_3c)) + (u32) (__UINTPTR_TYPE__) node_ptr)));
        record_ptr = (void *) (&item_ptr->u32_8);
        state = FUN_fix6ded7a_00331fd8(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b11_00_002d84e0_tmp, object_ptr->ptr_14)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, item_ptr->voidptr_c)))), object2);
        if (0 < state)
        {
          offset = delta + (-1);
          label_2:
          if (distance <= offset)
            goto label_3;

          goto label_4;
        }
        distance = delta + 1;
        if (state < 0)
          goto label_2;
        if ((item_ptr->u32_8 >> 0x1c) == 0)
        {
          if (0 < delta)
          {
            record_ptr = (LocalView_p2r9s_b11_00_002d84e0_ptr *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_3c)) + (u32) (__UINTPTR_TYPE__) node_ptr)));
            state = FUN_fix6ded7a_00331fd8(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b11_00_002d84e0_tmp, object_ptr->ptr_14)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, record_ptr->voidptr_4)))), object2);
            if (state == 0)
            {
              data_word = record_ptr->u32_0;
              goto label_5;
            }
          }
          if ((object_ptr->s32_40 + (-1)) <= delta)
            goto label_4;
          node_ptr = (LocalView_p2r9s_b11_00_002d84e0_tmp9 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_3c)) + (u32) (__UINTPTR_TYPE__) node_ptr)));
          record_ptr = ((void *) node_ptr) + 0x10;
          object_ptr = (void *) FUN_cbb1_fix99aa22_00331fd8(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b11_00_002d84e0_tmp, object_ptr->ptr_14)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9s_b11_00_002d84e0_tmp, node_ptr->ptr_14)))), object2);
          if (object_ptr != 0)
            goto label_4;
          data_word = record_ptr->u32_0;
        }
        else
        {
          data_word = record_ptr->u32_0;
        }
        label_5:
        switch (data_word >> 0x1c)
        {
          default:
            goto label_4;

          case 1:
            field_value = 1;
            goto label_6;

          case 2:
            field_value = 2;
            label_6:
          if (object3 != 0)
          {
            *object3 = field_value;
          }

            if (object4 != 0)
          {
            *object4 = ((s32) ((s16) record_ptr->u16_2)) & 0xfff;
          }
            if (object5 != 0)
          {
            word = (u16) record_ptr->u32_0;
            goto label_7;
          }
            goto label_8;

          case 3:
            if (object3 != 0)
          {
            *object3 = 0;
          }
            break;

          case 4:
            field_value = 0x10;
            goto label_9;

          case 5:
            field_value = 0x11;
            label_9:
          if (object3 != 0)
          {
            *object3 = field_value;
          }

            break;

          case 6:
            if (object3 != 0)
          {
            *object3 = 0x12;
          }

        }


        if (object4 != 0)
        {
          word = (u16) record_ptr->u32_0;
          object5 = object4;
          label_7:
          *object5 = (u32) word;

        }
        label_8:
        frame.slot_34 = 1;

      }
    }
    label_4:
    FUN_002d8230(value);

  }
  return frame.slot_34;
  label_3:
  state = offset - distance;

  goto label_1;
}
/* gt-local-literal: compiler-generated switch jump table */
