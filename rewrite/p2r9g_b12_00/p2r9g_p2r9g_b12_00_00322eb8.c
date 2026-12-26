/* GT PSP EBOOT 0x00322eb8 - leaf helper */
#include "p2r9g_b12_00.h"
extern void FUN_00322c84_wide(void *object, u32 value2) __asm__("FUN_00322c84");
s32 p2r9g_p2r9g_b12_00_00322eb8(Arg0Object_dc8afd *value, void *value2, u32 value3)
{
  s16 state;
  u16 offset;
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b12_00_00322eb8_ptr *object_ptr;
  u32 status;
  u16 mode;
  LocalView_p2r9g_b12_00_00322eb8_ptr2 *item_ptr;
  void *call_ptr;
  u16 word;
  LocalView_p2r9g_b12_00_00322eb8_tmp5 *node_ptr;
  u32 delta;
  u32 distance;
  void *data_ptr;
  void *work_ptr;
  LocalView_p2r9g_b12_00_00322eb8_ptr3 *record_ptr;
  LocalView_p2r9g_b12_00_00322eb8_ptr4 *owner_ptr;
  LocalView_p2r9g_b12_00_00322eb8_tmp10 *target_ptr;
  u8 *value_bytes = (u8 *) value;
  aux_ptr = (void *) FUN_00322d94(value, value2);
  node_ptr = (LocalView_p2r9g_b12_00_00322eb8_tmp5 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) aux_ptr)) << 4));
  if (((s32) ((__UINTPTR_TYPE__) aux_ptr)) < 0)
  {
    value->u16_e = 1;
    value->u16_c = 0;
  }
  else
  {
    while (1)
    {
      owner_ptr = (LocalView_p2r9g_b12_00_00322eb8_ptr4 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) value_bytes + (u32) (__UINTPTR_TYPE__) node_ptr)));
      node_ptr = (LocalView_p2r9g_b12_00_00322eb8_tmp5 *) ((__INTPTR_TYPE__) ((s32) owner_ptr->s16_6));
      if (((s32) ((__UINTPTR_TYPE__) node_ptr)) < 0)
        break;
      record_ptr = ((void *) value) + (((s32) ((__INTPTR_TYPE__) value2)) * 0x10);
      work_ptr = value2;
      do
      {
        FUN_00322c84_wide(record_ptr, 0xffffffff);
        item_ptr = ((void *) value) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x10);
        temp_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
        call_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
        state = item_ptr->s16_6;
        record_ptr->s16_8 = (s16) ((__INTPTR_TYPE__) node_ptr);
        owner_ptr->u16_6 = 0xffff;
        target_ptr = (LocalView_p2r9g_b12_00_00322eb8_tmp10 *) (((u8 *) work_ptr) + 1);
        record_ptr->s16_a = (s16) ((__INTPTR_TYPE__) aux_ptr);
        GT_STORE_P(record_ptr->ptr_0 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) call_ptr))));
        record_ptr = ((void *) record_ptr) + 0x10;
        item_ptr->u16_6 = 0xffff;
        aux_ptr = (void *) FUN_00322d0c(value, (s32) state, work_ptr);
        owner_ptr = ((void *) value) + (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x10);
        node_ptr = (LocalView_p2r9g_b12_00_00322eb8_tmp5 *) ((__INTPTR_TYPE__) ((s32) owner_ptr->s16_6));
        work_ptr = target_ptr;
      }
      while ((-1) < ((s32) ((__UINTPTR_TYPE__) node_ptr)));
      if (value2 == target_ptr)
        break;
      distance = FUN_00322e14(value, aux_ptr, 0);
      if (distance <= value3)
        goto label_1;
      aux_ptr = (void *) FUN_00322d94(value, value2);
      node_ptr = (LocalView_p2r9g_b12_00_00322eb8_tmp5 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x10));
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
      {
        distance = *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) node_ptr) + (u32) (__UINTPTR_TYPE__) value))));
        work_ptr = aux_ptr;
        do
        {
          object_ptr = ((void *) value) + (((s32) ((__INTPTR_TYPE__) work_ptr)) * 0x10);
          delta = object_ptr->u32_0;
          work_ptr = (void *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_6));
          object_ptr->u32_0 = (distance + delta) >> 1;
          distance = delta;
        }
        while ((-1) < ((s32) ((__UINTPTR_TYPE__) work_ptr)));
      }
    }

    owner_ptr->u16_e = 1;
    label_1:
    if (value2 != 0)
    {
      work_ptr = 0;
      aux_ptr = (void *) ((__INTPTR_TYPE__) (-1));
      node_ptr = (void *) value;
      do
      {
        offset = node_ptr->u16_e;
        if (offset != 0)
        {
          temp_ptr = aux_ptr;
          if (((s32) ((__UINTPTR_TYPE__) aux_ptr)) < 0)
          {
            label_2:
            word = (u16) ((__UINTPTR_TYPE__) temp_ptr);

            aux_ptr = work_ptr;
          }
          else
          {
            target_ptr = ((void *) value) + (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x10);
            mode = target_ptr->u16_e;
            call_ptr = (void *) ((__INTPTR_TYPE__) (-1));
            if (offset < mode)
              goto label_2;
            label_3:
            data_ptr = temp_ptr;

            if (offset != mode)
            {
              state = target_ptr->s16_6;
              label_4:
              temp_ptr = (void *) ((__INTPTR_TYPE__) ((s32) state));

              target_ptr = (LocalView_p2r9g_b12_00_00322eb8_tmp10 *) (value_bytes + (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 0x10));
              call_ptr = data_ptr;
              if (((s32) ((__UINTPTR_TYPE__) temp_ptr)) < 0)
                goto label_5;
              mode = target_ptr->u16_e;
              if (offset < mode)
                goto label_5;
              goto label_3;
            }
            if (target_ptr->s16_4 <= node_ptr->s16_4)
            {
              state = target_ptr->s16_6;
              goto label_4;
            }
            temp_ptr = data_ptr;
            label_5:
            word = (u16) ((__UINTPTR_TYPE__) temp_ptr);

            if (((s32) ((__UINTPTR_TYPE__) call_ptr)) < 0)
              goto label_2;
            *((s16 *) ((value_bytes + (((s32) ((__INTPTR_TYPE__) call_ptr)) * 0x10)) + 6)) = (s16) ((__INTPTR_TYPE__) work_ptr);
          }
          node_ptr->u16_6 = word;
        }
        work_ptr = ((u8 *) work_ptr) + 1;
        node_ptr = (LocalView_p2r9g_b12_00_00322eb8_tmp5 *) (((u8 *) node_ptr) + 0x10);
      }
      while (value2 != work_ptr);
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
      {
        node_ptr = (LocalView_p2r9g_b12_00_00322eb8_tmp5 *) (value_bytes + (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x10));
        offset = node_ptr->u16_e;
        aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) node_ptr->s16_4));
        state = node_ptr->s16_6;
        if (((s32) ((__UINTPTR_TYPE__) aux_ptr)) < (-1))
        {
          aux_ptr = (void *) ((__INTPTR_TYPE__) (-1));
        }
        node_ptr->u16_c = 0;
        distance = 0;
        while (1)
        {
          delta = 1 << ((offset - 1) & 0x1f);
          if (state < 0)
            break;
          for (; status = distance & delta, distance = distance ^ delta, status != 0; delta = delta >> 1)
          {
          }

          node_ptr = (LocalView_p2r9g_b12_00_00322eb8_tmp5 *) (value_bytes + (state * 0x10));
          offset = node_ptr->u16_e;
          state = node_ptr->s16_6;
          if (((s32) (__INTPTR_TYPE__) aux_ptr) < node_ptr->s16_4)
          {
            aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) node_ptr->s16_4));
          }
          node_ptr->s16_c = (s16) distance;
        }

        return (s32) ((__INTPTR_TYPE__) aux_ptr);
      }
    }

  }
  return -1;
}
