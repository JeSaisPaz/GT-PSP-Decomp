/* GT PSP EBOOT 0x0037f234 - leaf helper */
#include "p2r9g_b13_01.h"
#include "../include/gt_div.h"
u32 p2r9g_p2r9g_b13_01_0037f234(u32 value, Arg1Object_5f5451 *value2)
{
  Frame_0037f234 frame;
  u8 state;
  u8 *aux_ptr;
  s16 *cursor;
  u8 *scan_ptr;
  LocalView_p2r9g_b13_01_0037f234_ptr4 *object_ptr;
  u32 offset;
  void *walk_ptr;
  u32 word;
  u32 data_word;
  u8 *offset_ptr;
  void *position_ptr;
  u16 field_value;
  u32 raw_word;
  LocalView_p2r9g_b13_01_0037f234_ptr6 *item_ptr;
  u32 bits;
  LocalView_p2r9g_b13_01_0037f234_tmp8 *node_ptr;
  LocalView_p2r9g_b13_01_0037f234_ptr7 *record_ptr;
  void *range_ptr;
  u32 code_word;
  s32 delta;
  u16 token;
  void *limit_ptr;
  (void) value;
  frame.slot_4c = 0;
  do
  {
    if (gen_data_0056ee50 != 0)
    {
      sceAudioOutputBlocking_00476ba0(value2->u32_4, 0, 0);
      sceKernelExitThread_00476aa8(0);
      return 0;
    }
    frame.slot_48 = 0;
    GT_STORE_P(frame.slot_38 , (LocalView_p2r9g_b13_01_0037f234_ptr6 *) ((__INTPTR_TYPE__) (frame.slot_4c * 0x700)));
    frame.slot_44 = 0;
    do
    {
      frame.slot_40 = 0;
      offset = 0;
      scan_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) gen_arru8_0056eed4) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9g_b13_01_0037f234_ptr6, frame.slot_38)))));
      do
      {
        offset = offset + 1;
        *scan_ptr = 0;
        scan_ptr = scan_ptr + 1;
      }
      while (offset < 0x70);
      GT_STORE_P(frame.slot_34 , (void *) gen_arru8_0056fcd4);
      record_ptr = (void *) gen_arrs32_0056fcd4;
      delta = 0;
      do
      {
        cursor = GT_LOAD_P(void, gen_ptr_005700e4);
        node_ptr = (LocalView_p2r9g_b13_01_0037f234_tmp8 *) ((__INTPTR_TYPE__) (delta * 0x40));
        if (record_ptr->s32_1c != 0)
        {
          offset = record_ptr->s32_18;
          frame.slot_40 = frame.slot_40 + 1;
          if ((offset & 0x400) == 0)
          {
            if ((offset & 0x100) == 0)
            {
              range_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
              if (range_ptr != 0)
              {
                offset = 0;
                object_ptr = GT_LOAD_P(void, gen_ptr_005700e4);
                do
                {
                  offset = offset + 1;
                  object_ptr->u8_0 = 0;
                  scan_ptr = GT_LOAD_P(void, gen_ptr_005700e0);
                  object_ptr = (LocalView_p2r9g_b13_01_0037f234_ptr4 *) (((u8 *) object_ptr) + 1);
                }
                while (offset < 0x70);
                state = record_ptr->u8_18;
                if (state == 1)
                {
                  if (0xf < record_ptr->s32_4)
                  {
                    if (((s32) (__INTPTR_TYPE__) GT_LOAD_P(void, record_ptr->voidptr_4)) < ((s32) (__INTPTR_TYPE__) ((void *) (GT_LOAD_P(u8, record_ptr->ptr_20) + 0x10))))
                    {
                      GT_STORE_P(record_ptr->ptr_20 , (void *) GT_LOAD_P(u8, record_ptr->ptr_10));
                      offset_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) range_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, record_ptr->ptr_10))));
                      offset = 0;
                      do
                      {
                        offset = offset + 1;
                        *scan_ptr = *offset_ptr;
                        offset_ptr = offset_ptr + 1;
                        scan_ptr = scan_ptr + 1;
                      }
                      while (offset < 0x10);
                    }
                    else
                    {
                      offset_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) range_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, record_ptr->ptr_20))));
                      offset = 0;
                      do
                      {
                        offset = offset + 1;
                        *scan_ptr = *offset_ptr;
                        offset_ptr = offset_ptr + 1;
                        scan_ptr = scan_ptr + 1;
                      }
                      while (offset < 0x10);
                    }
                    label_1:
                    range_ptr = (void *) FUN_fix57d3e5_0037fb50(cursor, GT_LOAD_P(void, gen_ptr_005700e0), gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) gen_arru8_0056fd04 + (u32) (__UINTPTR_TYPE__) node_ptr));

                    if (range_ptr == ((void *) ((__INTPTR_TYPE__) 3)))
                    {
                      GT_STORE_P(record_ptr->ptr_14 , (void *) GT_LOAD_P(u8, record_ptr->ptr_20));
                      GT_STORE_P(record_ptr->ptr_20 , (void *) GT_LOAD_P(u8, record_ptr->ptr_10));
                    }
                    else
                    {
                      if (range_ptr != ((void *) ((__INTPTR_TYPE__) 6)))
                      {
                        range_ptr = GT_LOAD_P(u8, record_ptr->ptr_20) + 0x10;
                        goto label_2;
                      }
                      range_ptr = (void *) GT_LOAD_P(u8, record_ptr->ptr_20);
                      GT_STORE_P(record_ptr->ptr_20 , (void *) (((u8 *) range_ptr) + 0x10));
                      GT_STORE_P(record_ptr->ptr_10 , (void *) range_ptr);
                    }
                  }
                }
                else
                  if (state < 2)
                {
                  if (state == 0)
                  {
                    if (((s32) (__INTPTR_TYPE__) GT_LOAD_P(void, record_ptr->voidptr_4)) < ((s32) (__INTPTR_TYPE__) ((void *) (GT_LOAD_P(u8, record_ptr->ptr_20) + 0x10))))
                    {
                      GT_STORE_P(record_ptr->ptr_20 , 0);
                      goto label_3;
                    }
                    offset_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) range_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, record_ptr->ptr_20))));
                    offset = 0;
                    do
                    {
                      offset = offset + 1;
                      *scan_ptr = *offset_ptr;
                      aux_ptr = GT_LOAD_P(void, gen_ptr_005700e0);
                      offset_ptr = offset_ptr + 1;
                      scan_ptr = scan_ptr + 1;
                    }
                    while (offset < 0x10);
                    GT_STORE_P(record_ptr->ptr_20 , (void *) (GT_LOAD_P(u8, record_ptr->ptr_20) + 0x10));
                    FUN_b715_fixf1a964_0037fb50(cursor, aux_ptr, ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) gen_arru8_0056fd04) + (u32) (__UINTPTR_TYPE__) node_ptr)));
                  }
                }
                else
                  if ((state == 2) && (0xf < record_ptr->s32_4))
                {
                  if (((s32) (__INTPTR_TYPE__) ((void *) ((void *) (GT_LOAD_P(u8, record_ptr->ptr_20) + 0x10)))) <= ((s32) (__INTPTR_TYPE__) ((void *) GT_LOAD_P(void, record_ptr->voidptr_4))))
                  {
                    offset_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) range_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, record_ptr->ptr_20)))));
                    offset = 0;
                    do
                    {
                      offset = offset + 1;
                      *scan_ptr = *offset_ptr;
                      offset_ptr = offset_ptr + 1;
                      scan_ptr = scan_ptr + 1;
                    }
                    while (offset < 0x10);
                    goto label_1;
                  }
                  GT_STORE_P(record_ptr->ptr_20 , 0);
                  goto label_3;
                }
              }
            }
            else
            {
              range_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
              if (range_ptr != 0)
              {
                if ((offset & 1) == 0)
                {
                  position_ptr = (void *) GT_LOAD_P(u8, record_ptr->ptr_20);
                  if ((offset & 0x200) == 0)
                  {
                    if (((void *) GT_LOAD_P(void, record_ptr->voidptr_4)) < (position_ptr + 0x38))
                      goto label_4;
                    label_5:
                    FUN_fix8eb33d_0037fb24(GT_LOAD_P(void, gen_ptr_005700e4), ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) range_ptr) + (u32) (__UINTPTR_TYPE__) position_ptr)), 0x38);

                    range_ptr = GT_LOAD_P(u8, record_ptr->ptr_20) + 0x38;
                  }
                  else
                  {
                    if (((void *) GT_LOAD_P(void, record_ptr->voidptr_4)) < (position_ptr + 0x70))
                    {
                      label_4:
                      FUN_0037fb00(GT_LOAD_P(void, gen_ptr_005700e4), 0, 0x70);

                      FUN_e6bf_fixe6e91b_0037fb24(cursor, ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) range_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, record_ptr->ptr_20)))), (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, record_ptr->voidptr_4))) - ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(u8, record_ptr->ptr_20))))));
                      GT_STORE_P(record_ptr->ptr_20 , 0);
                      label_3:
                      record_ptr->s32_1c = 0;

                      goto label_6;
                    }
                    label_7:
                    FUN_fix8eb33d_0037fb24(GT_LOAD_P(void, gen_ptr_005700e4), ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) range_ptr) + (u32) (__UINTPTR_TYPE__) position_ptr)), 0x70);

                    range_ptr = GT_LOAD_P(u8, record_ptr->ptr_20) + 0x70;
                  }
                  label_2:
                  GT_STORE_P(record_ptr->ptr_20 , (void *) range_ptr);

                }
                else
                {
                  walk_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_4);
                  if ((offset & 0x200) == 0)
                  {
                    if (0x37 < ((s32) (((u32) ((__UINTPTR_TYPE__) walk_ptr)))))
                    {
                      position_ptr = (void *) GT_LOAD_P(u8, record_ptr->ptr_20);
                      if ((position_ptr + 0x38) < walk_ptr)
                        goto label_5;
                      walk_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) walk_ptr) - ((u8 *) position_ptr)));
                      FUN_3b94_fix485591_0037fb24(GT_LOAD_P(void, gen_ptr_005700e4), ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) range_ptr) + (u32) (__UINTPTR_TYPE__) position_ptr)), walk_ptr);
                      position_ptr = (void *) ((__INTPTR_TYPE__) 0x38);
                      goto label_8;
                    }
                    walk_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) walk_ptr) - ((u8 *) GT_LOAD_P(u8, record_ptr->ptr_20))));
                    FUN_3b94_fix485591_0037fb24(GT_LOAD_P(void, gen_ptr_005700e4), ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) range_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, record_ptr->ptr_20)))), walk_ptr);
                    GT_STORE_P(record_ptr->ptr_20 , 0);
                    position_ptr = (void *) ((__INTPTR_TYPE__) (0x38 - ((s32) ((__INTPTR_TYPE__) walk_ptr))));
                    while (1)
                    {
                      scan_ptr = ((s32) ((__INTPTR_TYPE__) cursor)) + walk_ptr;
                      if (((s32) (__INTPTR_TYPE__) position_ptr) <= ((s32) (__INTPTR_TYPE__) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34)->voidptr_4)))
                        break;
                      FUN_3406_0037fb24(scan_ptr, range_ptr, GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34)->s32_4);
                      walk_ptr = walk_ptr + GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34)->s32_4;
                      position_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) position_ptr)) - GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34)->s32_4));
                    }

                  }
                  else
                  {
                    if (0x6f < ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
                    {
                      position_ptr = (void *) GT_LOAD_P(u8, record_ptr->ptr_20);
                      if ((position_ptr + 0x70) < walk_ptr)
                        goto label_7;
                      walk_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) walk_ptr) - ((u8 *) position_ptr)));
                      FUN_3b94_fix485591_0037fb24(GT_LOAD_P(void, gen_ptr_005700e4), ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) range_ptr) + (u32) (__UINTPTR_TYPE__) position_ptr)), walk_ptr);
                      position_ptr = (void *) ((__INTPTR_TYPE__) 0x70);
                      label_8:
                      GT_STORE_P(record_ptr->ptr_20 , 0);

                      FUN_3406_0037fb24(((s32) ((__INTPTR_TYPE__) cursor)) + walk_ptr, range_ptr, ((u8 *) position_ptr) - ((u8 *) walk_ptr));
                      GT_STORE_P(record_ptr->ptr_20 , (u8 *) ((__INTPTR_TYPE__) (((u8 *) position_ptr) - ((u8 *) walk_ptr))));
                      goto label_6;
                    }
                    walk_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) walk_ptr) - ((u8 *) GT_LOAD_P(u8, record_ptr->ptr_20))));
                    FUN_3b94_fix485591_0037fb24(GT_LOAD_P(void, gen_ptr_005700e4), ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) range_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(u8, record_ptr->ptr_20)))), walk_ptr);
                    GT_STORE_P(record_ptr->ptr_20 , 0);
                    position_ptr = (void *) ((__INTPTR_TYPE__) (0x70 - ((s32) ((__INTPTR_TYPE__) walk_ptr))));
                    while (1)
                    {
                      scan_ptr = ((s32) ((__INTPTR_TYPE__) cursor)) + walk_ptr;
                      if (((s32) (__INTPTR_TYPE__) position_ptr) <= ((s32) (__INTPTR_TYPE__) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34)->voidptr_4)))
                        break;
                      FUN_3406_0037fb24(scan_ptr, range_ptr, GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34)->s32_4);
                      walk_ptr = walk_ptr + GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34)->s32_4;
                      position_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) position_ptr)) - GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34)->s32_4));
                    }

                  }
                  FUN_3b94_0037fb24(scan_ptr, range_ptr, position_ptr);
                  GT_STORE_P(*((GT_PTR32(void) *) (((LocalView_p2r9g_b13_01_NestedView_0037f234_1 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34) + 0x20)))), (void *) ((*((s32 *) (((LocalView_p2r9g_b13_01_NestedView_0037f234_1 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34) + 0x20))))) + position_ptr));
                }
              }
            }
          }
          label_6:
          cursor = GT_LOAD_P(void, gen_ptr_005700e4);

          range_ptr = 0;
          object_ptr = GT_LOAD_P(void, gen_ptr_005700e4);
          do
          {
            offset = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcec)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
            if ((offset & 0x100000) == 0)
            {
              *((u32 *) (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) gen_data_0056fd08) + (u32) (__UINTPTR_TYPE__) node_ptr)))) = 0x7f;
            }
            else
            {
              walk_ptr = gt_ptr_from_u32(*((u32 *) (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) gen_arrs32_0056fd0c) + (u32) (__UINTPTR_TYPE__) node_ptr)))));
              position_ptr = gt_ptr_from_u32(*((u32 *) (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) gen_arrs32_0056fd10) + (u32) (__UINTPTR_TYPE__) node_ptr)))));
              limit_ptr = (void *) ((__INTPTR_TYPE__) gt_sdiv((u32) ((((u8 *) walk_ptr) - ((u8 *) position_ptr)) * 0x7f), (s32) ((__INTPTR_TYPE__) walk_ptr)));
              *((u32 *) (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) gen_data_0056fd08) + (u32) (__UINTPTR_TYPE__) node_ptr)))) = (u32) ((__UINTPTR_TYPE__) limit_ptr);
              if (((s32) ((__UINTPTR_TYPE__) limit_ptr)) < 0)
              {
                *((u32 *) (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) gen_data_0056fd08) + (u32) (__UINTPTR_TYPE__) node_ptr)))) = 0;
              }
              position_ptr = position_ptr + 1;
              *((u32 *) (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) gen_arrs32_0056fd10) + (u32) (__UINTPTR_TYPE__) node_ptr)))) = gt_u32_from_ptr(position_ptr);
              if (((s32) (__INTPTR_TYPE__) walk_ptr) <= ((s32) (__INTPTR_TYPE__) position_ptr))
              {
                *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcec)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = offset & 0xffefffff;
                *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fd10)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = 0;
                if ((offset & 0x10000) == 0)
                {
                  if ((offset & 0x20000) == 0)
                  {
                    if ((offset & 0x40000) != 0)
                    {
                      *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcec)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = offset & 0xffebffff;
                      ((u32 *) gen_arru8_0056fcf0)[delta * 0x10] = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fef0)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                    }
                    goto label_9;
                  }
                  field_value = *((u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru16_0056ff04)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  token = *((u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru16_0056ff06)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  word = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fef4)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  code_word = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fefc)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  bits = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056ff00)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcec)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = offset & 0xffedffff;
                  ((u32 *) gen_arru8_0056fcf0)[delta * 0x10] = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fef0)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcf4)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = word;
                }
                else
                {
                  field_value = *((u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru16_0056ff04)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  token = *((u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru16_0056ff06)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  word = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fef4)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  data_word = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fedc)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  raw_word = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fee0)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  code_word = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fefc)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  bits = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056ff00)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcec)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = offset & 0xffeeffff;
                  ((u32 *) gen_arru8_0056fcf0)[delta * 0x10] = *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fef0)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))));
                  *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcf4)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = word;
                  *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcdc)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = data_word;
                  *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fce0)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = raw_word;
                }
                *((u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru16_0056fd04)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = field_value;
                *((u16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru16_0056fd06)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = token;
                *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcfc)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = code_word;
                *((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fd00)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = bits;
              }
            }
            label_9:
            walk_ptr = (void *) gt_ptr_from_u32(*((u32 *) (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) gen_data_0056fd08) + (u32) (__UINTPTR_TYPE__) node_ptr)))));

            if ((((*((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcec)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))))) & 0x100) == 0) || (((*((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arru32_0056fcec)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))))) & 0x200) == 0))
            {
              position_ptr = (void *) ((__INTPTR_TYPE__) ((((*((s32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arrs32_0056fce0)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))))) * ((s32) ((__INTPTR_TYPE__) walk_ptr))) / 0x7f) * ((s32) object_ptr->s16_0)));
              limit_ptr = (void *) ((__INTPTR_TYPE__) ((((*((s32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arrs32_0056fcdc)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))))) * ((s32) ((__INTPTR_TYPE__) walk_ptr))) / 0x7f) * ((s32) object_ptr->s16_0)));
              position_ptr = position_ptr + (((u32) (((s32) ((__INTPTR_TYPE__) position_ptr)) >> 0x1f)) >> 0x14);
              limit_ptr = limit_ptr + (((u32) (((s32) ((__INTPTR_TYPE__) limit_ptr)) >> 0x1f)) >> 0x14);
            }
            else
            {
              limit_ptr = (void *) ((__INTPTR_TYPE__) ((((*((s32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arrs32_0056fcdc)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))))) * ((s32) ((__INTPTR_TYPE__) walk_ptr))) / 0x7f) * ((s32) cursor[((s32) ((__INTPTR_TYPE__) range_ptr)) * 2])));
              position_ptr = (void *) ((__INTPTR_TYPE__) ((((*((s32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arrs32_0056fce0)) + ((u32) ((__UINTPTR_TYPE__) node_ptr)))))) * ((s32) ((__INTPTR_TYPE__) walk_ptr))) / 0x7f) * ((s32) (cursor + (((s32) ((__INTPTR_TYPE__) range_ptr)) * 2))[1])));
              limit_ptr = limit_ptr + (((u32) (((s32) ((__INTPTR_TYPE__) limit_ptr)) >> 0x1f)) >> 0x14);
              position_ptr = position_ptr + (((u32) (((s32) ((__INTPTR_TYPE__) position_ptr)) >> 0x1f)) >> 0x14);
            }
            item_ptr = (LocalView_p2r9g_b13_01_0037f234_ptr6 *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) gen_arru8_0056eed4)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_01_0037f234_ptr6, frame.slot_38)))) + (((s32) ((__INTPTR_TYPE__) range_ptr)) * 4)));
            walk_ptr = (void *) ((__INTPTR_TYPE__) (((s32) item_ptr->s16_0) + (((s32) ((__INTPTR_TYPE__) limit_ptr)) >> 0xc)));
            if (0x7ffe < ((s32) (__INTPTR_TYPE__) walk_ptr))
            {
              walk_ptr = (void *) ((__INTPTR_TYPE__) 0x7fff);
            }
            position_ptr = (void *) ((__INTPTR_TYPE__) (((s32) item_ptr->s16_2) + (((s32) ((__INTPTR_TYPE__) position_ptr)) >> 0xc)));
            if (0x7ffe < ((s32) (__INTPTR_TYPE__) position_ptr))
            {
              position_ptr = (void *) ((__INTPTR_TYPE__) 0x7fff);
            }
            range_ptr = range_ptr + 1;
            if (((s32) (__INTPTR_TYPE__) walk_ptr) < (-0x8000))
            {
              walk_ptr = (void *) ((__INTPTR_TYPE__) (-0x8000));
            }
            if (((s32) (__INTPTR_TYPE__) position_ptr) < (-0x8000))
            {
              position_ptr = (void *) ((__INTPTR_TYPE__) (-0x8000));
            }
            item_ptr->s16_0 = (s16) ((__INTPTR_TYPE__) walk_ptr);
            object_ptr = ((void *) object_ptr) + 2;
            item_ptr->s16_2 = (s16) ((__INTPTR_TYPE__) position_ptr);
          }
          while (((s32) (((u32) ((__UINTPTR_TYPE__) range_ptr)))) < 0x1c);
        }
        delta = delta + 1;
        GT_STORE_P(frame.slot_34 , (void *) (((LocalView_p2r9g_b13_01_NestedView_0037f234_1 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0037f234_1, frame.slot_34) + 0x40))));
        record_ptr = ((void *) record_ptr) + 0x40;
      }
      while (delta < 8);
      frame.slot_44 = frame.slot_44 + 1;
      GT_STORE_P(frame.slot_38 , (void *) (((LocalView_p2r9g_b13_01_0037f234_ptr6 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b13_01_0037f234_ptr6, frame.slot_38) + 0x70))));
      frame.slot_48 = frame.slot_48 | frame.slot_40;
    }
    while (frame.slot_44 < 0x10);
    if (frame.slot_48 == 0)
    {
      sceKernelWaitEventFlag_00476a10(gen_data_005700e8, 1, 0x20, 0, 0);
    }
    sceAudioOutputBlocking_5f3d_00476ba0(value2->u32_4, 0x8000, gen_arru8_0056eed4 + (frame.slot_4c * 0x700));
    frame.slot_4c = frame.slot_4c ^ 1;
  }
  while (1);
}
