/* GT PSP EBOOT 0x003394b8 - leaf helper */
#include "p2r9s_b12_01.h"
u32 p2r9s_p2r9s_b12_01_003394b8(Arg0Object_919a19 *value)
{
  Frame_003394b8 frame;
  u8 state;
  u8 *aux_ptr;
  u8 *temp_ptr;
  u8 word;
  void *call_ptr;
  LocalView_p2r9s_b12_01_003394b8_ptr3 *object_ptr;
  LocalView_p2r9s_b12_01_003394b8_tmp2 *item_ptr;
  u8 *data_ptr;
  u8 *work_ptr;
  LocalView_p2r9s_b12_01_003394b8_ptr6 *node_ptr;
  LocalView_p2r9s_b12_01_003394b8_tmp3 *record_ptr;
  LocalView_p2r9s_b12_01_003394b8_ptr7 *owner_ptr;
  u32 result;
  u8 *state_ptr;
  u8 *value_ptr;
  GT_PTR32(GT_PTR32(GT_PTR32(u32))) *context_ptr;
  LocalView_p2r9s_b12_01_003394b8_ptr11 *target_ptr;
  LocalView_p2r9s_b12_01_003394b8_ptr12 *slot_ptr;
  void *cursor;
  u8 *scan_ptr;
  GT_PTR32(GT_PTR32(GT_PTR32(GT_PTR32(u32)))) *target;
  LocalView_p2r9s_b12_01_003394b8_ptr15 *entry_ptr;
  LocalView_p2r9s_b12_01_003394b8_tmp6 *link_ptr;
  LocalView_p2r9s_b12_01_003394b8_ptr16 *handle_ptr;
  gen_data_005654e4 = value->u32_10;
  GT_STORE_P(frame.slot_88 , 0);
  call_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
  if (((s32) ((__INTPTR_TYPE__) call_ptr)) < 0)
  {
    call_ptr = ((u8 *) call_ptr) + 7;
  }
  GT_STORE_P(frame.slot_84 , (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) call_ptr)) >> 3) + 1)));
  if (0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, frame.slot_84))))
  {
    GT_STORE_P(frame.slot_88 , (void *) FUN_e85b_1ee7_0036061c((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, frame.slot_84))));
    if (((s32) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, frame.slot_84))))) < 1)
    {
      call_ptr = (void *) GT_LOAD_P(void, value->voidptr_8);
      goto label_1;
    }
    call_ptr = 0;
    do
    {
      *((u8 *) (((u32) ((__UINTPTR_TYPE__) call_ptr)) + GT_LOAD_P(void, frame.slot_88))) = 0;
      call_ptr = ((u8 *) call_ptr) + 1;
    }
    while (call_ptr < GT_LOAD_P(void, frame.slot_84));
  }
  call_ptr = (void *) GT_LOAD_P(void, value->voidptr_8);
  label_1:
  item_ptr = (LocalView_p2r9s_b12_01_003394b8_tmp2 *) (((u8 *) call_ptr) + 7);

  if ((-1) < ((s32) ((__UINTPTR_TYPE__) call_ptr)))
  {
    item_ptr = call_ptr;
  }
  scan_ptr = GT_LOAD_P(void, frame.slot_88) + (((u32) ((__UINTPTR_TYPE__) item_ptr)) >> 3);
  *scan_ptr = ((u8) (1 << (GenSrem((s32) ((__INTPTR_TYPE__) call_ptr), 8) & 0x1fU))) | (*scan_ptr);
  FUN_00333d8c(value, &frame.slot_88);
  frame.slot_3c = FUN_00333e30(value, &frame.slot_88);
  handle_ptr = (void *) (&value->ptr_14);
  do
  {
    call_ptr = (void *) FUN_00334074(value);
    if (((s32) ((__UINTPTR_TYPE__) call_ptr)) < 0)
    {
      if (GT_LOAD_P(void, frame.slot_88) != 0)
      {
        thunk_FUN_af41_0035dfc0((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, frame.slot_88)));
      }
      return frame.slot_3c;
    }
    call_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) call_ptr)) * 0x10));
    *((u8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr16, value->ptr_14))) + ((u32) ((__UINTPTR_TYPE__) call_ptr)))) + 9))) = 1;
    GT_STORE_P(frame.slot_80 , (void *) (&frame.slot_80));
    GT_STORE_P(frame.slot_7c , (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr15, frame.slot_80));
    FUN_fixa0f791_00338a7c(value, GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr15, frame.slot_80), ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) call_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr16, value->ptr_14)))));
    GT_STORE_P(frame.slot_50 , (void *) (&frame.slot_58));
    frame.slot_48 = 0;
    frame.slot_58 = 0;
    frame.slot_54 = 0;
    entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr15, frame.slot_80);
    GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr6, frame.slot_50));
    if (((void *) (&frame.slot_80)) != ((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr15, frame.slot_80)))
    {
      do
      {
        target = ((void *) entry_ptr) + 0x14;
        if (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, entry_ptr->voidptr_18))) < 1)
        {
          entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr15, entry_ptr->ptr_0);
        }
        else
        {
          context_ptr = 0;
          if ((*((s8 *) (GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), *target)))) == '\0')
          {
            do
            {
              context_ptr = (GT_PTR32(GT_PTR32(GT_PTR32(u32))) *) (((u8 *) context_ptr) + 1);
              if (GT_LOAD_P(void, entry_ptr->voidptr_18) == context_ptr)
              {
                entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr15, entry_ptr->ptr_0);
                goto label_2;
              }
            }
            while ((*((s8 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) (GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), *target))) + (u32) (__UINTPTR_TYPE__) context_ptr))))) == '\0');
            word = entry_ptr->u8_8;
          }
          else
          {
            word = entry_ptr->u8_8;
          }
          frame.slot_78 = (((u32) (((u32) GenLoadLE(&frame.slot_78, 1, 3)) & 16777215)) << 8) | (((u32) word) & 255);
          GT_STORE_P(frame.slot_70 , (void *) GT_LOAD_P(void, entry_ptr->voidptr_18));
          GT_STORE_P(frame.slot_74 , 0);
          if ((0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70)))) && ((GT_STORE_P(frame.slot_74 , (void *) FUN_e85b_1ee7_0036061c((s32) ((__INTPTR_TYPE__) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70)))), 0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70))))))
          {
            item_ptr = 0;
            context_ptr = GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), *target);
            while (1)
            {
              scan_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) item_ptr) + (u32) (__UINTPTR_TYPE__) context_ptr));
              state_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74)) + (u32) (__UINTPTR_TYPE__) item_ptr));
              item_ptr = ((void *) item_ptr) + 1;
              *state_ptr = *scan_ptr;
              if (((void *) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70)) <= ((void *) item_ptr))
                break;
              context_ptr = GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), *target);
            }

          }
          node_ptr = (void *) FUN_0044d058(frame.slot_5c, &frame.slot_78);
          if (((void *) node_ptr) == (&frame.slot_58))
          {
            state = entry_ptr->u8_8;
            owner_ptr = (void *) FUN_0035e344(0x18);
            GT_STORE_P(owner_ptr->ptr_0 , (void *) gen_tbl_004d53d8);
            owner_ptr->u32_4 = 0;
            owner_ptr->u32_8 = 0;
            GT_STORE_P(owner_ptr->ptr_c , 0);
            owner_ptr->u32_10 = 0;
            owner_ptr->u8_14 = state ^ 1;
            GT_STORE_P(frame.slot_a0 , (void *) GT_LOAD_P(void, entry_ptr->voidptr_c));
            GT_STORE_P(frame.slot_9c , (void *) GT_LOAD_P(void, entry_ptr->voidptr_10));
            slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, owner_ptr->ptr_c);
            if (((void *) slot_ptr) == GT_LOAD_P(void, owner_ptr->voidptr_10))
            {
              fn_str_vector_m_insert_aux_0044b48c(&owner_ptr->u32_8, slot_ptr, &frame.slot_a0);
            }
            else
            {
              if (slot_ptr == 0)
              {
                item_ptr = 0;
              }
              else
              {
                GT_STORE_P(slot_ptr->ptr_4 , (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_9c));
                GT_STORE_P(slot_ptr->ptr_0 , (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_a0));
                item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, owner_ptr->ptr_c);
              }
              GT_STORE_P(owner_ptr->ptr_c , (void *) (((void *) item_ptr) + 8));
            }
            slot_ptr = (void *) FUN_0044cf00(frame.slot_5c, &frame.slot_78);
            if (((void *) node_ptr) == slot_ptr)
            {
              label_3:
              frame.slot_6c[0] = (u8) frame.slot_78;

            }
            else
            {
              if ((frame.slot_78 & 0xff) == 0)
              {
                if (slot_ptr->s8_10 != '\0')
                  goto label_3;
              }
              else
                if (slot_ptr->s8_10 == '\0')
              {
                GT_STORE_P(slot_ptr->ptr_1c , (void *) owner_ptr);
                goto label_4;
              }
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, slot_ptr->ptr_18);
              if (((void *) item_ptr) <= ((void *) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70)))
              {
                if (((void *) item_ptr) < ((void *) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70)))
                {
                  GT_STORE_P(slot_ptr->ptr_1c , (void *) owner_ptr);
                }
                else
                {
                  if (0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70))))
                  {
                    scan_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_14);
                    state = *scan_ptr;
                    if (GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74)->u32_0 < state)
                    {
                      frame.slot_6c[0] = (u8) frame.slot_78;
                      goto label_5;
                    }
                    context_ptr = 0;
                    if (GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74)->u32_0 <= state)
                    {
                      do
                      {
                        context_ptr = (GT_PTR32(GT_PTR32(GT_PTR32(u32))) *) (((u8 *) context_ptr) + 1);
                        if (GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70) == context_ptr)
                          break;
                        state = scan_ptr[(s32) ((__INTPTR_TYPE__) context_ptr)];
                        if (((u32) ((__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74))[(s32) ((__INTPTR_TYPE__) context_ptr)])) < state)
                        {
                          frame.slot_6c[0] = (u8) frame.slot_78;
                          goto label_5;
                        }
                      }
                      while (((u32) ((__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74))[(s32) ((__INTPTR_TYPE__) context_ptr)])) <= state);
                    }
                  }
                  if (((s32) (((u32) ((__UINTPTR_TYPE__) item_ptr)))) < 1)
                  {
                    GT_STORE_P(slot_ptr->ptr_1c , (void *) owner_ptr);
                  }
                  else
                  {
                    scan_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_14);
                    state = *scan_ptr;
                    if (state < GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74)->u32_0)
                    {
                      GT_STORE_P(slot_ptr->ptr_1c , (void *) owner_ptr);
                    }
                    else
                    {
                      cursor = 0;
                      if (GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74)->u32_0 < state)
                      {
                        GT_STORE_P(slot_ptr->ptr_1c , (void *) owner_ptr);
                      }
                      else
                      {
                        do
                        {
                          cursor = ((u8 *) cursor) + 1;
                          if (item_ptr == cursor)
                          {
                            GT_STORE_P(slot_ptr->ptr_1c , (void *) owner_ptr);
                            goto label_4;
                          }
                          state = scan_ptr[(__UINTPTR_TYPE__) cursor];
                          if (state < ((u32) ((__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74))[(__UINTPTR_TYPE__) cursor])))
                          {
                            GT_STORE_P(slot_ptr->ptr_1c , (void *) owner_ptr);
                            goto label_4;
                          }
                        }
                        while (state <= ((u32) ((__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74))[(__UINTPTR_TYPE__) cursor])));
                        GT_STORE_P(slot_ptr->ptr_1c , (void *) owner_ptr);
                      }
                    }
                  }
                }
                goto label_4;
              }
              frame.slot_6c[0] = (u8) frame.slot_78;
            }
            label_5:
            GT_STORE_P(frame.slot_68 , 0);

            GT_STORE_P(frame.slot_64 , (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70));
            if ((0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70)))) && ((GT_STORE_P(frame.slot_68 , (void *) FUN_e85b_1ee7_0036061c((s32) ((__INTPTR_TYPE__) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_70)))), 0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_64))))))
            {
              item_ptr = 0;
              do
              {
                scan_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74)) + (u32) (__UINTPTR_TYPE__) item_ptr));
                state_ptr = ((u32) ((__UINTPTR_TYPE__) item_ptr)) + GT_LOAD_P(void, frame.slot_68);
                item_ptr = (LocalView_p2r9s_b12_01_003394b8_tmp2 *) (((u8 *) item_ptr) + 1);
                *state_ptr = *scan_ptr;
              }
              while (((void *) item_ptr) < ((void *) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_64)));
            }
            frame.slot_60 = 0;
            item_ptr = (void *) FUN_0044d8d4(frame.slot_5c, slot_ptr, frame.slot_6c);
            if (GT_LOAD_P(void, frame.slot_68) != 0)
            {
              thunk_FUN_af41_0035dfc0((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, frame.slot_68)));
            }
            GT_STORE_P(item_ptr->ptr_1c , (void *) owner_ptr);
          }
          else
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, node_ptr->ptr_1c);
            GT_STORE_P(frame.slot_98 , (void *) GT_LOAD_P(void, entry_ptr->voidptr_c));
            GT_STORE_P(frame.slot_94 , (void *) GT_LOAD_P(void, entry_ptr->voidptr_10));
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr6, item_ptr->ptr_c);
            if (node_ptr == GT_LOAD_P(void, item_ptr->voidptr_10))
            {
              fn_str_vector_m_insert_aux_0044b48c((LocalView_p2r9s_b12_01_003394b8_tmp2 *) (((u8 *) item_ptr) + 8), node_ptr, &frame.slot_98);
            }
            else
            {
              if (node_ptr == 0)
              {
                cursor = 0;
              }
              else
              {
                GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_94));
                GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(GT_PTR32(u32))), frame.slot_98));
                cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr6, item_ptr->ptr_c);
              }
              GT_STORE_P(item_ptr->ptr_c , (void *) (((u8 *) cursor) + 8));
            }
          }
          label_4:
          if (GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74) == 0)
          {
            entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr15, entry_ptr->ptr_0);
          }
          else
          {
            thunk_FUN_af41_0035dfc0((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74)));
            entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr15, entry_ptr->ptr_0);
          }

        }
        label_2:
        ;

      }
      while (((void *) (&frame.slot_80)) != ((void *) entry_ptr));
    }
    temp_ptr = GT_LOAD_P(void, gen_ptr_004b2180);
    aux_ptr = GT_LOAD_P(void, gen_ptr_004b217c);
    if (((void *) (&frame.slot_58)) != GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr6, frame.slot_50))
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr6, frame.slot_50);
      do
      {
        object_ptr = (void *) FUN_0035e344(0x10);
        GT_STORE_P(object_ptr->voidptr_8 , 0);
        GT_STORE_P(object_ptr->voidptr_c , 0);
        GT_STORE_P(object_ptr->ptr_4 , 0);
        GT_STORE_P(object_ptr->ptr_0 , (void *) temp_ptr);
        GT_STORE_P(frame.slot_8c , (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, node_ptr->ptr_1c));
        if (GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c) != 0)
        {
          ((u32 *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c))[1] + 1;
        }
        GT_STORE_P(frame.slot_90 , (void *) temp_ptr);
        if (((void *) object_ptr) != (&frame.slot_90))
        {
          target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, object_ptr->ptr_4);
          if ((target_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, target_ptr->ptr_4), GT_STORE_P(target_ptr->ptr_4 , (LocalView_p2r9s_b12_01_003394b8_tmp2 *) (((u8 *) item_ptr) + (-1))), ((__UINTPTR_TYPE__) (((void *) item_ptr) + (-1))) == 0)))
          {
            GT_LOAD_FN(Vcall_003394b8_1, GT_LOAD_P(Vtable_003394b8_ptr11, target_ptr->ptr_0)->ptr_4)(target_ptr);
          }
          GT_STORE_P(object_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c));
          if (GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c) != 0)
          {
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c))[1] + 1;
          }
        }
        GT_STORE_P(frame.slot_90 , (void *) aux_ptr);
        if ((GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c) != 0) && ((item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c))[1], (void *) ((void *) (((u8 *) item_ptr) + (-1)))), ((__UINTPTR_TYPE__) (((void *) item_ptr) + (-1))) == 0)))
        {
          GT_LOAD_FN(Vcall_003394b8_1, GT_LOAD_P(Vtable_003394b8_obj1, ((LocalView_p2r9s_b12_01_003394b8_obj1 *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c))->ptr_0)->ptr_4)(((LocalView_p2r9s_b12_01_003394b8_obj1 *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, frame.slot_8c)));
        }
        GT_STORE_P(frame.slot_74 , (void *) GT_LOAD_P(void, node_ptr->voidptr_18));
        frame.slot_78 = 0;
        if ((0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74)))) && ((frame.slot_78 = FUN_f5f9_0036061c((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74)), 0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74))))))
        {
          cursor = 0;
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, node_ptr->ptr_14);
          while (1)
          {
            data_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) item_ptr) + (u32) (__UINTPTR_TYPE__) cursor));
            value_ptr = frame.slot_78 + cursor;
            cursor = cursor + 1;
            *value_ptr = *data_ptr;
            if (((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_74)) <= cursor)
              break;
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, node_ptr->ptr_14);
          }

        }
        FUN_00333d8c(value, &frame.slot_78);
        work_ptr = (void *) FUN_cbb1_00333e30(value, &frame.slot_78);
        GT_STORE_P(object_ptr->ptr_8 , (void *) work_ptr);
        GT_STORE_P(object_ptr->ptr_c , (void *) (GT_LOAD_P(u8, *((GT_PTR32(u8) *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) call_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, handle_ptr->voidptr_0))))) + 0xc)))));
        GT_STORE_P(*((GT_PTR32(GT_PTR32(u8)) *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) call_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, handle_ptr->voidptr_0))))) + 0xc)), (void *) object_ptr);
        if (frame.slot_78 != 0)
        {
          thunk_FUN_af41_0035dfc0(frame.slot_78);
        }
        node_ptr = (void *) FUN_0035b100(node_ptr);
      }
      while (((void *) (&frame.slot_58)) != node_ptr);
    }
    item_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
    GT_STORE_P(frame.slot_40 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) call_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, handle_ptr->voidptr_0))))));
    if (item_ptr != 0)
    {
      node_ptr = 0;
      cursor = 0;
      do
      {
        link_ptr = cursor + 7;
        if ((-1) < ((s32) ((__UINTPTR_TYPE__) cursor)))
        {
          link_ptr = cursor;
        }
        if ((((((s32) ((u32) (*((u8 *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_003394b8_1, frame.slot_40)->voidptr_0)) + (gt_u32_from_ptr(link_ptr) >> 3)))))) >> (GenSrem((s32) ((__INTPTR_TYPE__) cursor), 8) & 0x1fU)) & 1U) != 0) && ((link_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) gt_ptr_from_u32((u32) gt_u32_from_ptr(cursor) * 4 + gt_u32_from_ptr(GT_LOAD_P(u8, value->ptr_4))))), link_ptr != 0)))
        {
          do
          {
            target_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_4);
            owner_ptr = (void *) node_ptr;
            if (((void *) target_ptr) == GT_LOAD_P(void, gen_ptr_005654d8))
            {
              link_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp6, link_ptr->ptr_c);
            }
            else
            {
              item_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_0);
              if ((target_ptr != 0) && (GT_LOAD_P(void, gen_ptr_005654d8) != 0))
              {
                item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_003394b8_4, GT_LOAD_P(Vtable_003394b8_ptr11, target_ptr->ptr_0)->ptr_8)(target_ptr));
                record_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_003394b8_2, GT_LOAD_P(Vtable_003394b8_gen_ptr_005654d8, ((LocalView_p2r9s_b12_01_003394b8_gen_ptr_005654d8 *) GT_LOAD_P(void, gen_ptr_005654d8))->ptr_0)->ptr_8)(((LocalView_p2r9s_b12_01_003394b8_gen_ptr_005654d8 *) GT_LOAD_P(void, gen_ptr_005654d8))));
                target_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_4);
                if (((void *) item_ptr) == record_ptr)
                {
                  item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_003394b8_5, GT_LOAD_P(Vtable_003394b8_ptr11, target_ptr->ptr_0)->ptr_c)(target_ptr, GT_LOAD_P(void, gen_ptr_005654d8)));
                  if (item_ptr != 0)
                  {
                    link_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp6, link_ptr->ptr_c);
                    goto label_6;
                  }
                  target_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_4);
                }
                item_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_0);
              }
              item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_003394b8_2, GT_LOAD_P(Vtable_003394b8_ptr11, target_ptr->ptr_0)->ptr_18)(target_ptr));
              if (item_ptr == 0)
              {
                link_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp6, link_ptr->ptr_c);
              }
              else
              {
                if (node_ptr != 0)
                {
                  target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, node_ptr->ptr_4);
                  do
                  {
                    if (((void *) ((void *) target_ptr)) == ((void *) GT_LOAD_P(void, link_ptr->voidptr_4)))
                    {
                      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp3, link_ptr->ptr_8);
                      label_7:
                      record_ptr = (void *) (((u8 *) item_ptr) + 7);

                      if ((-1) < ((s32) ((__UINTPTR_TYPE__) item_ptr)))
                      {
                        record_ptr = (void *) item_ptr;
                      }
                      scan_ptr = (void *) (GT_LOAD_P(void, owner_ptr->voidptr_8) + (((u32) ((__UINTPTR_TYPE__) record_ptr)) >> 3));
                      *scan_ptr = ((u8) (1 << (GenSrem((s32) ((__INTPTR_TYPE__) item_ptr), 8) & 0x1fU))) | (*scan_ptr);
                      label_8:
                      owner_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_10);

                    }
                    else
                      if (target_ptr == 0)
                    {
                      owner_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_10);
                    }
                    else
                    {
                      if (GT_LOAD_P(void, link_ptr->voidptr_4) == 0)
                        goto label_8;
                      item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_003394b8_4, GT_LOAD_P(Vtable_003394b8_ptr11, target_ptr->ptr_0)->ptr_8)(target_ptr));
                      record_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_003394b8_2, GT_LOAD_P(Vtable_003394b8_obj2, ((LocalView_p2r9s_b12_01_003394b8_obj2 *) GT_LOAD_P(void, link_ptr->voidptr_4))->ptr_0)->ptr_8)(((LocalView_p2r9s_b12_01_003394b8_obj2 *) GT_LOAD_P(void, link_ptr->voidptr_4))));
                      if (((void *) item_ptr) == record_ptr)
                      {
                        item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_003394b8_3, GT_LOAD_P(Vtable_003394b8_obj3, ((LocalView_p2r9s_b12_01_003394b8_obj3 *) ((void *) GT_LOAD_P(void, owner_ptr->voidptr_4)))->ptr_0)->ptr_c)((void *) GT_LOAD_P(void, owner_ptr->voidptr_4), link_ptr->u32_4));
                        if (item_ptr != 0)
                        {
                          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp3, link_ptr->ptr_8);
                          goto label_7;
                        }
                        owner_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_10);
                      }
                      else
                      {
                        owner_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_10);
                      }
                    }
                    if (owner_ptr == 0)
                      break;
                    target_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_4);
                  }
                  while (1);
                }
                owner_ptr = (void *) FUN_0035e344(0x14);
                record_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_4);
                item_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
                GT_STORE_P(owner_ptr->ptr_0 , (void *) gen_tbl_004d68f8);
                GT_STORE_P(owner_ptr->ptr_4 , (void *) ((void *) record_ptr));
                if (record_ptr != 0)
                {
                  record_ptr->s32_4 = record_ptr->s32_4 + 1;
                }
                if (((s32) ((__UINTPTR_TYPE__) item_ptr)) < 0)
                {
                  item_ptr = ((void *) item_ptr) + 7;
                }
                item_ptr = (LocalView_p2r9s_b12_01_003394b8_tmp2 *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) item_ptr)) >> 3) + 1));
                target_ptr = (void *) (owner_ptr + 2);
                GT_STORE_P(owner_ptr->ptr_0 , (void *) gen_tbl_004d68e8);
                owner_ptr->u32_8 = 0;
                GT_STORE_P(owner_ptr->ptr_c , (void *) item_ptr);
                if (item_ptr != 0)
                {
                  result = FUN_f5f9_0036061c((void *) item_ptr);
                  owner_ptr->u32_8 = result;
                  if (0 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, owner_ptr->ptr_c))))
                  {
                    record_ptr = 0;
                    item_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_0);
                    while (1)
                    {
                      *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + ((u32) ((__UINTPTR_TYPE__) record_ptr))))) = 0;
                      record_ptr = record_ptr + 1;
                      if (((void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, owner_ptr->ptr_c)) <= ((void *) record_ptr))
                        break;
                      item_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_0);
                    }

                  }
                }
                GT_STORE_P(owner_ptr->ptr_10 , (void *) ((void *) node_ptr));
                record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp3, link_ptr->ptr_8);
                item_ptr = (void *) (((u8 *) record_ptr) + 7);
                if ((-1) < ((s32) ((__UINTPTR_TYPE__) record_ptr)))
                {
                  item_ptr = (void *) record_ptr;
                }
                scan_ptr = (void *) (GT_LOAD_P(void, target_ptr->voidptr_0) + (((u32) ((__UINTPTR_TYPE__) item_ptr)) >> 3));
                *scan_ptr = ((u8) (1 << (GenSrem((s32) ((__INTPTR_TYPE__) record_ptr), 8) & 0x1fU))) | (*scan_ptr);
                link_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp6, link_ptr->ptr_c);
              }
            }
            label_6:
            node_ptr = (void *) owner_ptr;

          }
          while (link_ptr != 0);
          item_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
        }
        aux_ptr = GT_LOAD_P(void, gen_ptr_004b2180);
        cursor = cursor + 1;
      }
      while (cursor < ((void *) item_ptr));
      if (node_ptr != 0)
      {
        do
        {
          owner_ptr = (void *) FUN_0035e344(0x10);
          owner_ptr->u32_4 = 0;
          owner_ptr->u32_8 = 0;
          GT_STORE_P(owner_ptr->ptr_c , 0);
          GT_STORE_P(owner_ptr->ptr_0 , (void *) aux_ptr);
          if (((void *) owner_ptr) != node_ptr)
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_tmp2, node_ptr->ptr_4);
            GT_STORE_P(owner_ptr->ptr_4 , (void *) ((void *) item_ptr));
            if (item_ptr != 0)
            {
              item_ptr->s32_4 = item_ptr->s32_4 + 1;
            }
          }
          FUN_00333d8c(value, ((void *) (((u8 *) node_ptr) + (8))));
          result = FUN_00333e30(value, ((void *) (((u8 *) node_ptr) + (8))));
          owner_ptr->u32_8 = result;
          GT_STORE_P(owner_ptr->ptr_c , (void *) (GT_LOAD_P(void, *((GT_PTR32(void) *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) call_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, handle_ptr->voidptr_0)))) + 0xc))))));
          GT_STORE_P(*((GT_PTR32(u32) *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) call_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, handle_ptr->voidptr_0)))) + 0xc))), (void *) owner_ptr);
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_003394b8_ptr6, node_ptr->ptr_10);
        }
        while (node_ptr != 0);
      }
    }
    FUN_0044d2f4(frame.slot_5c, frame.slot_54);
    FUN_0044e288(&frame.slot_80);
  }
  while (1);
}
