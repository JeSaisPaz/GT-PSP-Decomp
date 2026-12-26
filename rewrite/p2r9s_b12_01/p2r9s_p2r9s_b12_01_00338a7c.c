/* GT PSP EBOOT 0x00338a7c - leaf helper */
#include "p2r9s_b12_01.h"
void p2r9s_p2r9s_b12_01_00338a7c(void *value, u32 value2, s32 *object3)
{
  Frame_00338a7c frame;
  u8 word;
  LocalView_p2r9s_b12_01_00338a7c_tmp *object_ptr;
  u8 *aux_ptr;
  u32 result;
  LocalView_p2r9s_b12_01_00338a7c_tmp3 *item_ptr;
  u8 *temp_ptr;
  LocalView_p2r9s_b12_01_00338a7c_ptr3 *node_ptr;
  LocalView_p2r9s_b12_01_00338a7c_ptr4 *record_ptr;
  GT_PTR32(GT_PTR32(s32)) *call_ptr;
  u8 *data_ptr;
  u8 *work_ptr;
  GT_PTR32(GT_PTR32(u32)) *state_ptr;
  GT_PTR32(GT_PTR32(s32)) *value_ptr;
  GT_PTR32(GT_PTR32(u32)) *context_ptr;
  GT_PTR32(GT_PTR32(s32)) *target;
  LocalView_p2r9s_b12_01_00338a7c_ptr12 *owner_ptr;
  GT_PTR32(GT_PTR32(u32)) *handle;
  GT_PTR32(GT_PTR32(u32)) *link;
  u8 *cursor;
  LocalView_p2r9s_b12_01_00338a7c_ptr16 *target_ptr;
  u32 data_word;
  u32 offset;
  LocalView_p2r9s_b12_01_00338a7c_tmp6 *slot_ptr;
  item_ptr = GT_LOAD_P(void, gen_ptr_005654e4);
  if (((s32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_005654e4))) < 0)
  {
    item_ptr = GT_LOAD_P(void, gen_ptr_005654e4) + 7;
  }
  GT_STORE_P(frame.slot_8c , (void *) (&frame.slot_8c));
  GT_STORE_P(frame.slot_60 , (void *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) item_ptr)) >> 3) + 1)));
  frame.slot_70 = 1;
  GT_STORE_P(frame.slot_94 , (void *) (&frame.slot_94));
  GT_STORE_P(frame.slot_6c , 0);
  GT_STORE_P(frame.slot_68 , 0);
  frame.slot_64 = 0;
  GT_STORE_P(frame.slot_90 , (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, frame.slot_94));
  GT_STORE_P(frame.slot_88 , (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, frame.slot_8c));
  GT_STORE_P(frame.slot_44 , (void *) value);
  frame.slot_40 = value2;
  GT_STORE_P(frame.slot_3c , (void *) object3);
  if ((GT_LOAD_P(void, frame.slot_60) != 0) && ((frame.slot_64 = FUN_0036061c(GT_LOAD_P(void, frame.slot_60)), GT_LOAD_P(void, frame.slot_60) != 0)))
  {
    item_ptr = 0;
    do
    {
      *((u8 *) (((void *) item_ptr) + frame.slot_64)) = 0;
      item_ptr = ((void *) item_ptr) + 1;
    }
    while (((s32) (__INTPTR_TYPE__) (((void *) item_ptr))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, frame.slot_60))));
  }
  item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_tmp3, frame.slot_44)->voidptr_10);
  if (item_ptr != 0)
  {
    frame.slot_48 = 0;
    do
    {
      slot_ptr = (LocalView_p2r9s_b12_01_00338a7c_tmp6 *) ((__INTPTR_TYPE__) (frame.slot_48 + 7));
      if ((-1) < frame.slot_48)
      {
        slot_ptr = (LocalView_p2r9s_b12_01_00338a7c_tmp6 *) ((__INTPTR_TYPE__) frame.slot_48);
      }
      if ((((((s32) ((u32) (*((u8 *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_00338a7c_2, frame.slot_3c)->voidptr_0) + (((u32) ((__UINTPTR_TYPE__) slot_ptr)) >> 3)))))) >> (GenSrem(frame.slot_48, 8) & 0x1fU)) & 1U) != 0) && ((slot_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((frame.slot_48 * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_tmp3, frame.slot_44)->voidptr_4)))), slot_ptr != 0)))
      {
        do
        {
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr3, slot_ptr->ptr_4);
          if (((void *) node_ptr) == GT_LOAD_P(void, gen_ptr_005654d8))
          {
            slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_tmp6, slot_ptr->ptr_c);
          }
          else
          {
            (void) item_ptr;
            if ((node_ptr != 0) && (GT_LOAD_P(void, gen_ptr_005654d8) != 0))
            {
              item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00338a7c_2, GT_LOAD_P(Vtable_00338a7c_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr));
              object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00338a7c_2, GT_LOAD_P(Vtable_00338a7c_gen_ptr_005654d8, ((LocalView_p2r9s_b12_01_00338a7c_gen_ptr_005654d8 *) GT_LOAD_P(void, gen_ptr_005654d8))->ptr_0)->ptr_8)(((LocalView_p2r9s_b12_01_00338a7c_gen_ptr_005654d8 *) GT_LOAD_P(void, gen_ptr_005654d8))));
              node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr3, slot_ptr->ptr_4);
              if (((void *) item_ptr) == object_ptr)
              {
                item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00338a7c_3, GT_LOAD_P(Vtable_00338a7c_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, GT_LOAD_P(void, gen_ptr_005654d8)));
                if (item_ptr != 0)
                {
                  slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_tmp6, slot_ptr->ptr_c);
                  goto label_1;
                }
                node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr3, slot_ptr->ptr_4);
              }
              (void) item_ptr;
            }
            item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00338a7c_2, GT_LOAD_P(Vtable_00338a7c_ptr3, node_ptr->ptr_0)->ptr_18)(node_ptr));
            if (item_ptr == 0)
            {
              GT_STORE_P(frame.slot_84 , (void *) (&frame.slot_84));
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_tmp3, slot_ptr->ptr_8);
              GT_STORE_P(frame.slot_7c , 0);
              GT_STORE_P(frame.slot_78 , 0);
              frame.slot_74 = 0;
              offset = 0;
              GT_STORE_P(frame.slot_80 , (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, frame.slot_84));
              GT_LOAD_FN(Vcall_00338a7c_1, GT_LOAD_P(Vtable_00338a7c_obj1, ((LocalView_p2r9s_b12_01_00338a7c_obj1 *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr3, slot_ptr->ptr_4))->ptr_0)->ptr_14)(GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr3, slot_ptr->ptr_4), frame.slot_9f, &frame.slot_7c);
              frame.slot_4c = (s32) ((__INTPTR_TYPE__) (((void *) item_ptr) + 7));
              if ((-1) < ((s32) ((__UINTPTR_TYPE__) item_ptr)))
              {
                frame.slot_4c = (s32) ((__INTPTR_TYPE__) item_ptr);
              }
              frame.slot_4c = frame.slot_4c >> 3;
              frame.slot_50 = (s32) ((s8) (1 << (GenSrem((s32) ((__INTPTR_TYPE__) item_ptr), 8) & 0x1fU)));
              while (word = frame.slot_9f[0], offset < ((u32) ((((u8 *) GT_LOAD_P(void, frame.slot_78)) - ((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr4, frame.slot_7c))) >> 3)))
              {
                record_ptr = (void *) ((offset * 8) + GT_LOAD_P(u8, frame.slot_7c));
                item_ptr = GT_LOAD_P(void, gen_ptr_005654e4);
                if (((s32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_005654e4))) < 0)
                {
                  item_ptr = GT_LOAD_P(void, gen_ptr_005654e4) + 7;
                }
                item_ptr = (LocalView_p2r9s_b12_01_00338a7c_tmp3 *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) item_ptr)) >> 3) + 1));
                data_word = record_ptr->u32_4;
                result = record_ptr->u32_0;
                cursor = 0;
                if (item_ptr != 0)
                {
                  cursor = (void *) FUN_91c7_0036061c(item_ptr);
                  object_ptr = 0;
                  do
                  {
                    aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) object_ptr));
                    object_ptr = ((void *) object_ptr) + 1;
                    *aux_ptr = 0;
                  }
                  while (((void *) item_ptr) != object_ptr);
                }
                cursor[frame.slot_4c] = ((u8) frame.slot_50) | cursor[frame.slot_4c];
                object_ptr = (void *) FUN_00331da0(0x1c);
                if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
                {
                  object_ptr->u32_10 = data_word;
                  object_ptr->u32_c = result;
                  object_ptr->u8_8 = word;
                  object_ptr->u32_14 = 0;
                  GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) item_ptr));
                  if (item_ptr != 0)
                  {
                    result = FUN_0036061c(item_ptr);
                    object_ptr->u32_14 = result;
                    if (0 < object_ptr->s32_18)
                    {
                      item_ptr = 0;
                      aux_ptr = cursor;
                      do
                      {
                        *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) item_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_14))))) = *aux_ptr;
                        item_ptr = ((void *) item_ptr) + 1;
                        aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) item_ptr));
                      }
                      while (((s32) (__INTPTR_TYPE__) (((void *) item_ptr))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_18))));
                    }
                  }
                }
                FUN_00358078(object_ptr, &frame.slot_84);
                if (cursor == 0)
                {
                  offset = offset + 1;
                }
                else
                {
                  thunk_FUN_00360654(cursor);
                  offset = offset + 1;
                }
              }

              FUN_0044b124(GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr4, frame.slot_7c), GT_LOAD_P(void, frame.slot_78), &frame.slot_a0);
              if (GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr4, frame.slot_7c) != 0)
              {
                FUN_00331254((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr4, frame.slot_7c)));
              }
              if (((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, frame.slot_94)) == (&frame.slot_94))
              {
                if (((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, frame.slot_8c)) == (&frame.slot_8c))
                {
                  owner_ptr = (LocalView_p2r9s_b12_01_00338a7c_ptr12 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, frame.slot_84)) + 20);
                  if (((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, frame.slot_84)) != (&frame.slot_84))
                  {
                    context_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, frame.slot_84))[6]);
                    link = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, frame.slot_84))[4]);
                    handle = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, frame.slot_84))[3]);
                    item_ptr = 0;
                    if (0 < ((s32) ((__INTPTR_TYPE__) context_ptr)))
                    {
                      item_ptr = (void *) FUN_91c7_0036061c(context_ptr);
                      state_ptr = 0;
                      do
                      {
                        aux_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) item_ptr) + (u32) (__UINTPTR_TYPE__) state_ptr));
                        cursor = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) state_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, owner_ptr->ptr_0))));
                        state_ptr = (GT_PTR32(GT_PTR32(u32)) *) (((u8 *) state_ptr) + 1);
                        *aux_ptr = *cursor;
                      }
                      while (context_ptr != state_ptr);
                    }
                    GT_STORE_P(frame.slot_6c , (void *) handle);
                    GT_STORE_P(frame.slot_68 , (void *) link);
                    if (item_ptr != 0)
                    {
                      thunk_FUN_00360654(item_ptr);
                    }
                  }
                }
              }
              owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, frame.slot_84);
              if (((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, frame.slot_84)) != (&frame.slot_84))
              {
                do
                {
                  context_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_c);
                  handle = (void *) GT_LOAD_P(void, owner_ptr->voidptr_10);
                  if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_6c))) < ((s32) (__INTPTR_TYPE__) (context_ptr)))
                  {
                    context_ptr = (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_6c);
                  }
                  if (((s32) (__INTPTR_TYPE__) (handle)) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_68))))
                  {
                    handle = (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_68);
                  }
                  GT_STORE_P(frame.slot_6c , (void *) context_ptr);
                  GT_STORE_P(frame.slot_68 , (void *) handle);
                  if (owner_ptr->s8_8 == '\0')
                  {
                    item_ptr = (void *) FUN_00331da0(0x1c);
                    if (item_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
                    {
                      word = owner_ptr->u8_8;
                      context_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_10);
                      GT_STORE_P(item_ptr->ptr_c , (void *) GT_LOAD_P(void, owner_ptr->voidptr_c));
                      GT_STORE_P(item_ptr->ptr_10 , (void *) ((void *) context_ptr));
                      GT_STORE_P(item_ptr->ptr_8 , word);
                      GT_STORE_P(item_ptr->ptr_18 , 0);
                      context_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_18);
                      item_ptr->u32_14 = 0;
                      GT_STORE_P(item_ptr->ptr_18 , (void *) context_ptr);
                      if (0 < ((s32) ((__INTPTR_TYPE__) context_ptr)))
                      {
                        result = FUN_f5f9_0036061c(GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18));
                        item_ptr->u32_14 = result;
                        if (0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18))))
                        {
                          object_ptr = 0;
                          context_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_14);
                          while (1)
                          {
                            cursor = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) context_ptr));
                            aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, item_ptr->voidptr_14))));
                            object_ptr = (LocalView_p2r9s_b12_01_00338a7c_tmp *) (((u8 *) object_ptr) + 1);
                            *aux_ptr = *cursor;
                            if (GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18) <= ((void *) object_ptr))
                              break;
                            context_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_14);
                          }

                        }
                      }
                    }
                    FUN_00358078(item_ptr, &frame.slot_94);
                    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, owner_ptr->ptr_0);
                  }
                  else
                  {
                    item_ptr = (void *) FUN_00331da0(0x1c);
                    if (item_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
                    {
                      word = owner_ptr->u8_8;
                      context_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_10);
                      GT_STORE_P(item_ptr->ptr_c , (void *) GT_LOAD_P(void, owner_ptr->voidptr_c));
                      GT_STORE_P(item_ptr->ptr_10 , (void *) ((void *) context_ptr));
                      GT_STORE_P(item_ptr->ptr_8 , word);
                      GT_STORE_P(item_ptr->ptr_18 , 0);
                      context_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_18);
                      item_ptr->u32_14 = 0;
                      GT_STORE_P(item_ptr->ptr_18 , (void *) context_ptr);
                      if (0 < ((s32) ((__INTPTR_TYPE__) context_ptr)))
                      {
                        result = FUN_f5f9_0036061c(GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18));
                        item_ptr->u32_14 = result;
                        if (0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18))))
                        {
                          object_ptr = 0;
                          context_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_14);
                          while (1)
                          {
                            cursor = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) context_ptr));
                            aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, item_ptr->voidptr_14))));
                            object_ptr = (LocalView_p2r9s_b12_01_00338a7c_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + 1));
                            *aux_ptr = *cursor;
                            if (GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18) <= ((void *) object_ptr))
                              break;
                            context_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_14);
                          }

                        }
                      }
                    }
                    FUN_00358078(item_ptr, &frame.slot_8c);
                    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr12, owner_ptr->ptr_0);
                  }
                }
                while (((void *) (&frame.slot_84)) != ((void *) owner_ptr));
              }
              FUN_0044e288(&frame.slot_84);
              slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_tmp6, slot_ptr->ptr_c);
            }
            else
            {
              slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_tmp6, slot_ptr->ptr_c);
            }
          }
          label_1:
          ;

        }
        while (slot_ptr != 0);
        item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_tmp3, frame.slot_44)->voidptr_10);
      }
      frame.slot_48 = frame.slot_48 + 1;
    }
    while (((u32) frame.slot_48) < ((u32) ((__UINTPTR_TYPE__) item_ptr)));
  }
  if (((void *) (&frame.slot_8c)) != ((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, frame.slot_8c)))
  {
    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, frame.slot_8c);
    do
    {
      context_ptr = (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_6c);
      call_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_c);
      if (((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_6c)))) < ((s32) (__INTPTR_TYPE__) (((void *) call_ptr))))
      {
        target = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
        cursor = 0;
        if (0 < ((s32) ((__INTPTR_TYPE__) target)))
        {
          cursor = (void *) FUN_91c7_0036061c(target);
          value_ptr = 0;
          do
          {
            data_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((s32) ((__INTPTR_TYPE__) value_ptr))));
            aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_14))) + ((s32) ((__INTPTR_TYPE__) value_ptr))));
            value_ptr = (GT_PTR32(GT_PTR32(s32)) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) + 1));
            *data_ptr = *aux_ptr;
          }
          while (target != value_ptr);
        }
        item_ptr = (void *) FUN_00331da0(0x1c);
        if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != (-8))
        {
          item_ptr->s32_10 = ((s32) ((__INTPTR_TYPE__) call_ptr)) + (-1);
          GT_STORE_P(item_ptr->ptr_c , (void *) ((void *) context_ptr));
          GT_STORE_P(item_ptr->ptr_8 , 0);
          item_ptr->u32_14 = 0;
          GT_STORE_P(item_ptr->ptr_18 , (void *) target);
          if (0 < ((s32) ((__INTPTR_TYPE__) target)))
          {
            result = FUN_0036061c(target);
            item_ptr->u32_14 = result;
            if (0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18))))
            {
              slot_ptr = 0;
              aux_ptr = cursor;
              do
              {
                *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) slot_ptr))))) = *aux_ptr;
                slot_ptr = (LocalView_p2r9s_b12_01_00338a7c_tmp6 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) slot_ptr)) + 1));
                aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) slot_ptr))));
              }
              while (((void *) slot_ptr) < GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18));
            }
          }
        }
        FUN_00358078(item_ptr, &frame.slot_94);
        if (cursor != 0)
        {
          thunk_FUN_00360654(cursor);
        }
      }
      context_ptr = (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_68);
      call_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_10);
      if (((s32) (__INTPTR_TYPE__) (((void *) call_ptr))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_68)))))
      {
        target = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
        cursor = 0;
        if (0 < ((s32) ((__INTPTR_TYPE__) target)))
        {
          cursor = (void *) FUN_91c7_0036061c(target);
          value_ptr = 0;
          do
          {
            data_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((s32) ((__INTPTR_TYPE__) value_ptr))));
            aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_14))) + ((s32) ((__INTPTR_TYPE__) value_ptr))));
            value_ptr = (GT_PTR32(GT_PTR32(s32)) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) + 1));
            *data_ptr = *aux_ptr;
          }
          while (target != value_ptr);
        }
        item_ptr = (void *) FUN_00331da0(0x1c);
        if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != (-8))
        {
          GT_STORE_P(item_ptr->ptr_10 , (void *) ((void *) context_ptr));
          item_ptr->s32_c = ((s32) ((__INTPTR_TYPE__) call_ptr)) + 1;
          GT_STORE_P(item_ptr->ptr_8 , 0);
          item_ptr->u32_14 = 0;
          GT_STORE_P(item_ptr->ptr_18 , (void *) target);
          if (0 < ((s32) ((__INTPTR_TYPE__) target)))
          {
            result = FUN_0036061c(target);
            item_ptr->u32_14 = result;
            if (0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18))))
            {
              slot_ptr = 0;
              aux_ptr = cursor;
              do
              {
                *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) slot_ptr))))) = *aux_ptr;
                slot_ptr = (LocalView_p2r9s_b12_01_00338a7c_tmp6 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) slot_ptr)) + 1));
                aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) slot_ptr))));
              }
              while (((void *) slot_ptr) < GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18));
            }
          }
        }
        FUN_00358078(item_ptr, &frame.slot_94);
        if (cursor != 0)
        {
          thunk_FUN_00360654(cursor);
        }
      }
      GT_STORE_P(frame.slot_9c , 0);
      GT_STORE_P(frame.slot_98 , (void *) GT_LOAD_P(void, frame.slot_60));
      if (((s32) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, frame.slot_60))))) < 1)
      {
        label_2:
        if (GT_LOAD_P(void, frame.slot_98) != 0)
        {
          item_ptr = 0;
          call_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_14);
          while (1)
          {
            temp_ptr = (void *) ((LocalView_p2r9s_b12_01_00338a7c_tmp3 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + ((s32) ((__INTPTR_TYPE__) call_ptr)))));
            work_ptr = ((u32) ((__UINTPTR_TYPE__) item_ptr)) + GT_LOAD_P(void, frame.slot_9c);
            item_ptr = (LocalView_p2r9s_b12_01_00338a7c_tmp3 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + 1));
            *work_ptr = (*work_ptr) | (*temp_ptr);
            if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, frame.slot_98))) <= ((s32) (__INTPTR_TYPE__) (((void *) item_ptr))))
              break;
            call_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_14);
          }

        }

      }
      else
      {
        GT_STORE_P(frame.slot_9c , (void *) ((__INTPTR_TYPE__) FUN_f5f9_0036061c(GT_LOAD_P(void, frame.slot_98))));
        if (GT_LOAD_P(void, frame.slot_98) != 0)
        {
          item_ptr = 0;
          do
          {
            cursor = (void *) (frame.slot_64 + item_ptr);
            aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, frame.slot_9c))) + ((u32) ((__UINTPTR_TYPE__) item_ptr))));
            item_ptr = ((void *) item_ptr) + 1;
            *aux_ptr = *cursor;
          }
          while (((s32) (__INTPTR_TYPE__) (((void *) item_ptr))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, frame.slot_98))));
          goto label_2;
        }
      }
      if (((void *) (&frame.slot_64)) != (&frame.slot_9c))
      {
        if (frame.slot_64 != 0)
        {
          thunk_FUN_5ca4_0035dfc0(frame.slot_64);
        }
        frame.slot_64 = 0;
        GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(void, frame.slot_98));
        if ((GT_LOAD_P(void, frame.slot_98) != 0) && ((frame.slot_64 = FUN_f5f9_0036061c(GT_LOAD_P(void, frame.slot_98)), GT_LOAD_P(void, frame.slot_60) != 0)))
        {
          item_ptr = 0;
          do
          {
            cursor = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, frame.slot_9c))) + ((u32) ((__UINTPTR_TYPE__) item_ptr))));
            aux_ptr = (void *) (frame.slot_64 + item_ptr);
            item_ptr = ((void *) item_ptr) + 1;
            *aux_ptr = *cursor;
          }
          while (((s32) (__INTPTR_TYPE__) (((void *) item_ptr))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, frame.slot_60))));
        }
      }
      if (GT_LOAD_P(void, frame.slot_9c) == 0)
      {
        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, target_ptr->ptr_0);
      }
      else
      {
        thunk_FUN_af41_0035dfc0((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, frame.slot_9c)));
        target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, target_ptr->ptr_0);
      }
    }
    while (((void *) (&frame.slot_8c)) != ((void *) target_ptr));
  }
  if (((void *) (&frame.slot_94)) != ((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, frame.slot_94)))
  {
    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, frame.slot_94);
    do
    {
      FUN_fix6ded7a_00337900(frame.slot_40, ((void *) (((u8 *) target_ptr) + (8))));
      target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, target_ptr->ptr_0);
    }
    while (((void *) (&frame.slot_94)) != ((void *) target_ptr));
  }
  if (((void *) (&frame.slot_8c)) != ((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, frame.slot_8c)))
  {
    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, frame.slot_8c);
    do
    {
      FUN_fix6ded7a_00336778(frame.slot_40, ((void *) (((u8 *) target_ptr) + (8))));
      target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_00338a7c_ptr16, target_ptr->ptr_0);
    }
    while (((void *) (&frame.slot_8c)) != ((void *) target_ptr));
  }
  item_ptr = (void *) FUN_00331da0(0x1c);
  if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != (-8))
  {
    GT_STORE_P(item_ptr->ptr_10 , (void *) ((void *) GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_68)));
    GT_STORE_P(item_ptr->ptr_c , (void *) ((void *) GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_6c)));
    GT_STORE_P(item_ptr->ptr_8 , frame.slot_70);
    item_ptr->u32_14 = 0;
    GT_STORE_P(item_ptr->ptr_18 , (void *) GT_LOAD_P(void, frame.slot_60));
    if (GT_LOAD_P(void, frame.slot_60) != 0)
    {
      result = FUN_f5f9_0036061c(GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18));
      item_ptr->u32_14 = result;
      if (0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18))))
      {
        slot_ptr = 0;
        do
        {
          cursor = (void *) (frame.slot_64 + slot_ptr);
          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) slot_ptr))));
          slot_ptr = ((void *) slot_ptr) + 1;
          *aux_ptr = *cursor;
        }
        while (((void *) slot_ptr) < GT_LOAD_FN(Vcall_00338a7c_2, item_ptr->ptr_18));
      }
    }
  }
  FUN_70d5_00358078(item_ptr, frame.slot_40);
  if (frame.slot_64 != 0)
  {
    thunk_FUN_af41_0035dfc0((u32) frame.slot_64);
  }
  FUN_0044e288(&frame.slot_8c);
  FUN_0044e288(&frame.slot_94);
  return;
}
