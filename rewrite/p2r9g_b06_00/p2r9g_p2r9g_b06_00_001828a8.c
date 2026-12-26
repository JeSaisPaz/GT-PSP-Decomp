/* GT PSP EBOOT 0x001828a8 - leaf helper */
#include "p2r9g_b06_00.h"
s32 p2r9g_p2r9g_b06_00_001828a8(u32 value, Arg1Object_c9cd3d *object2)
{
  u8 *cursor;
  void *scan_ptr;
  u8 *walk_ptr;
  u8 word;
  u8 *offset_ptr;
  u8 *position_ptr;
  void *aux_ptr;
  do
  {
    cursor = (void *) FUN_001825dc(value);
  }
  while ((cursor == ((void *) ((__INTPTR_TYPE__) 0xb))) || ((cursor == ((void *) ((__INTPTR_TYPE__) 9))) || ((cursor == ((void *) ((__INTPTR_TYPE__) 0xd))) || ((cursor == ((void *) ((__INTPTR_TYPE__) 10))) || ((cursor == ((void *) ((__INTPTR_TYPE__) 0x20))) || (cursor == ((void *) ((__INTPTR_TYPE__) 0xc))))))));
  if (cursor == ((void *) ((__INTPTR_TYPE__) (-1))))
  {
    return -1;
  }
  FUN_0038234c(object2, 0, *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0)) + (-0xc))), 0);
  if ((((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x41U)) < 0x1a) || (((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x61U)) < 0x1a))
  {
    offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
    label_1:
    while (1)
    {
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
      aux_ptr = scan_ptr + 1;
      if (((*((u32 *) (offset_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (offset_ptr + (-4))))))
      {
        FUN_003824ec(object2, aux_ptr);
        offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
      }
      word = gen_u8_004b3430;
      *((s8 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) offset_ptr + (u32) (__UINTPTR_TYPE__) scan_ptr)))) = (s8) ((__INTPTR_TYPE__) cursor);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), aux_ptr);
      *((u32 *) (cursor + (-4))) = 0;
      *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) aux_ptr))) = word;
      cursor = (void *) FUN_001825dc(value);
      if (cursor == ((void *) ((__INTPTR_TYPE__) (-1))))
        break;
      if ((((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x30U)) < 10) || ((((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x41U)) < 0x1a) || (((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x61U)) < 0x1a)))
      {
        offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      }
      else
      {
        if (cursor != ((void *) ((__INTPTR_TYPE__) 0x5f)))
          break;
        offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      }
    }


    FUN_001e8958(value, cursor);
    return 0x100;
  }
  if (cursor == ((void *) ((__INTPTR_TYPE__) 0x5f)))
  {
    offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
    goto label_1;
  }
  if (cursor == ((void *) ((__INTPTR_TYPE__) 0x27)))
  {
    while (1)
    {
      cursor = (void *) FUN_001e89c8(value);
      if (cursor == ((void *) ((__INTPTR_TYPE__) (-1))))
      {
        return -1;
      }
      if (cursor == ((void *) ((__INTPTR_TYPE__) 0x27)))
        break;
      offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      aux_ptr = (GT_LOAD_P(u8, *((GT_PTR32(u8) *) (offset_ptr + (-0xc))))) + 1;
      if (((*((u32 *) (offset_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (offset_ptr + (-4))))))
      {
        FUN_003824ec(object2, aux_ptr);
        offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
      }
      else
      {
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
      }
      *((s8 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) offset_ptr + (u32) (__UINTPTR_TYPE__) scan_ptr)))) = (s8) ((__INTPTR_TYPE__) cursor);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      *((u32 *) (cursor + (-4))) = 0;
      GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), aux_ptr);
      *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) aux_ptr))) = gen_u8_004b3430;
    }

    return 0x100;
  }
  if ((cursor == ((void *) ((__INTPTR_TYPE__) 0x2d))) || (cursor == ((void *) ((__INTPTR_TYPE__) 0x2b))))
  {
    offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
    aux_ptr = (GT_LOAD_P(u8, *((GT_PTR32(u8) *) (offset_ptr + (-0xc))))) + 1;
    if (((*((u32 *) (offset_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (offset_ptr + (-4))))))
    {
      FUN_003824ec(object2, aux_ptr);
      offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
    }
    else
    {
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
    }
    word = gen_u8_004b3430;
    *((s8 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) offset_ptr + (u32) (__UINTPTR_TYPE__) scan_ptr)))) = (s8) ((__INTPTR_TYPE__) cursor);
    cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
    GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), aux_ptr);
    *((u32 *) (cursor + (-4))) = 0;
    *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) aux_ptr))) = word;
    cursor = (void *) FUN_001825dc(value);
    if ((9 < ((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x30U))) && (cursor != ((void *) ((__INTPTR_TYPE__) ((s32) 0x2e)))))
    {
      FUN_001e8958(value, cursor);
      if ((*((s32 *) (((void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0)) + (-4)))) < 0)
      {
        cursor = (u8 *) ((__INTPTR_TYPE__) ((s32) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0)->s8_0));
      }
      else
      {
        FUN_00384ff8(object2);
        cursor = (u8 *) ((__INTPTR_TYPE__) ((s32) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0)->s8_0));
      }
    }
  }
  if (cursor == ((void *) ((__INTPTR_TYPE__) 0x30)))
  {
    cursor = (void *) FUN_001825dc(value);
    if ((cursor == ((void *) ((__INTPTR_TYPE__) 0x78))) || (cursor == ((void *) ((__INTPTR_TYPE__) 0x58))))
    {
      offset_ptr = (void *) FUN_001825dc(value);
      if ((((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x61U)) < 6) || ((((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x41U)) < 6) || (((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x30U)) < 10)))
      {
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        while (1)
        {
          scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
          aux_ptr = scan_ptr + 1;
          if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
          {
            FUN_003824ec(object2, aux_ptr);
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
            scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
          }
          word = gen_u8_004b3430;
          *((s8 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) scan_ptr)))) = (s8) ((__INTPTR_TYPE__) offset_ptr);
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          *((u32 *) (cursor + (-4))) = 0;
          GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), aux_ptr);
          *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) cursor) + (u32) (__UINTPTR_TYPE__) aux_ptr))) = word;
          offset_ptr = (void *) FUN_001825dc(value);
          if ((((u32) ((__UINTPTR_TYPE__) offset_ptr)) == (-1)) || ((5 < ((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x61U))) && ((5 < ((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x41U))) && (9 < ((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x30U))))))
            break;
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        }

        label_2:
        FUN_826d_fixc243ba_001e8958(value, GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0));

        return 0x101;
      }
    }
    else
    {
      if ((cursor != ((void *) ((__INTPTR_TYPE__) 0x62))) && (cursor != ((void *) ((__INTPTR_TYPE__) 0x42))))
      {
        if (((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x30U)) < 8)
        {
          offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          while (1)
          {
            scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
            aux_ptr = scan_ptr + 1;
            if (((*((u32 *) (offset_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (offset_ptr + (-4))))))
            {
              FUN_003824ec(object2, aux_ptr);
              offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
              scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
            }
            word = gen_u8_004b3430;
            *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) cursor);
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
            GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
            *((u32 *) (cursor + (-4))) = 0;
            *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
            cursor = (void *) FUN_001825dc(value);
            if ((((u32) ((__UINTPTR_TYPE__) cursor)) == (-1)) || (7 < ((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x30U))))
              break;
            offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          }

          goto label_3;
        }
        FUN_001e8958(value, cursor);
        cursor = (u8 *) ((__INTPTR_TYPE__) 0x30);
        goto label_4;
      }
      offset_ptr = (void *) FUN_001825dc(value);
      if (((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x30U)) < 2)
      {
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        while (1)
        {
          scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
          aux_ptr = scan_ptr + 1;
          if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
          {
            FUN_003824ec(object2, aux_ptr);
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
            scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
          }
          word = gen_u8_004b3430;
          *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) offset_ptr);
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          *((u32 *) (cursor + (-4))) = 0;
          GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
          offset_ptr = (void *) FUN_001825dc(value);
          if ((((u32) ((__UINTPTR_TYPE__) offset_ptr)) == (-1)) || (1 < ((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x30U))))
            break;
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        }

        goto label_2;
      }
    }
    FUN_0ea4_fix33195f_001e8958(value, GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0));
    FUN_001e8958(value, cursor);
    cursor = (u8 *) ((__INTPTR_TYPE__) 0x30);
    label_4:
    offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);

    while (1)
    {
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
      aux_ptr = scan_ptr + 1;
      if (((*((u32 *) (offset_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (offset_ptr + (-4))))))
      {
        FUN_003824ec(object2, aux_ptr);
        offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
      }
      word = gen_u8_004b3430;
      *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) cursor);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
      *((u32 *) (cursor + (-4))) = 0;
      *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
      cursor = (void *) FUN_001825dc(value);
      if (((u32) ((__UINTPTR_TYPE__) cursor)) == (-1))
        goto label_5;
      if (9 < ((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x30U)))
        break;
      offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
    }

    if (cursor != ((void *) ((__INTPTR_TYPE__) ((s32) 0x2e))))
    {
      label_5:
      if ((cursor != ((void *) ((__INTPTR_TYPE__) 0x65))) && (cursor != ((void *) ((__INTPTR_TYPE__) 0x45))))
      {
        FUN_001e8958(value, cursor);
        return 0x101;
      }

      offset_ptr = (void *) FUN_001825dc(value);
      if ((offset_ptr == ((void *) ((__INTPTR_TYPE__) 0x2b))) || (offset_ptr == ((void *) ((__INTPTR_TYPE__) 0x2d))))
      {
        scan_ptr = (void *) FUN_001825dc(value);
        if (((u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) - 0x30U)) < 10)
        {
          position_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          walk_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (position_ptr + (-0xc))));
          aux_ptr = walk_ptr + 1;
          if (((*((u32 *) (position_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (position_ptr + (-4))))))
          {
            FUN_003824ec(object2, aux_ptr);
            position_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
            walk_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (position_ptr + (-0xc))));
          }
          word = gen_u8_004b3430;
          *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) position_ptr)) + ((u32) ((__UINTPTR_TYPE__) walk_ptr))))) = (s8) ((__INTPTR_TYPE__) cursor);
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
          *((u32 *) (cursor + (-4))) = 0;
          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
          walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
          aux_ptr = cursor + 1;
          if (((*((u32 *) (walk_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (walk_ptr + (-4))))))
          {
            FUN_003824ec(object2, aux_ptr);
            walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
            cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
          }
          word = gen_u8_004b3430;
          *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((u32) ((__UINTPTR_TYPE__) cursor))))) = (s8) ((__INTPTR_TYPE__) offset_ptr);
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          *((u32 *) (cursor + (-4))) = 0;
          GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          while (1)
          {
            offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
            aux_ptr = offset_ptr + 1;
            if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
            {
              FUN_003824ec(object2, aux_ptr);
              cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
              offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
            }
            word = gen_u8_004b3430;
            *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) offset_ptr))))) = (s8) ((__INTPTR_TYPE__) scan_ptr);
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
            *((u32 *) (cursor + (-4))) = 0;
            GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
            *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
            scan_ptr = (void *) FUN_001825dc(value);
            if ((((u32) ((__UINTPTR_TYPE__) scan_ptr)) == (-1)) || (9 < ((u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) - 0x30U))))
              break;
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          }

          label_6:
          FUN_61ae_001e8958(value, scan_ptr);

          return 0x101;
        }
        FUN_001e8958(value, scan_ptr);
      }
      else
        if (((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x30U)) < 10)
      {
        walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
        aux_ptr = scan_ptr + 1;
        if (((*((u32 *) (walk_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (walk_ptr + (-4))))))
        {
          FUN_003824ec(object2, aux_ptr);
          walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
        }
        word = gen_u8_004b3430;
        *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) cursor);
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        *((u32 *) (cursor + (-4))) = 0;
        GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
        *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        while (1)
        {
          scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
          aux_ptr = scan_ptr + 1;
          if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
          {
            FUN_003824ec(object2, aux_ptr);
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
            scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
          }
          word = gen_u8_004b3430;
          *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) offset_ptr);
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          *((u32 *) (cursor + (-4))) = 0;
          GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
          offset_ptr = (void *) FUN_001825dc(value);
          if ((((u32) ((__UINTPTR_TYPE__) offset_ptr)) == (-1)) || (9 < ((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x30U))))
            break;
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        }

        goto label_7;
      }
      FUN_001e8958(value, offset_ptr);
      label_3:
      FUN_61ae_001e8958(value, cursor);

      return 0x101;
    }
    offset_ptr = (void *) FUN_001825dc(value);
    if (((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x30U)) < 10)
    {
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      aux_ptr = (void *) ((__INTPTR_TYPE__) ((*((s32 *) (cursor + (-0xc)))) + 1));
      if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
      {
        FUN_003824ec(object2, aux_ptr);
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
      }
      else
      {
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
      }
      word = gen_u8_004b3430;
      *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = 0x2e;
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      *((u32 *) (cursor + (-4))) = 0;
      GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
      *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      while (1)
      {
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
        aux_ptr = scan_ptr + 1;
        if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
        {
          FUN_003824ec(object2, aux_ptr);
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
        }
        word = gen_u8_004b3430;
        *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) offset_ptr);
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        *((u32 *) (cursor + (-4))) = 0;
        GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
        *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
        offset_ptr = (void *) FUN_001825dc(value);
        if ((((u32) ((__UINTPTR_TYPE__) offset_ptr)) == (-1)) || (9 < ((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x30U))))
          break;
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      }

    }
    if ((offset_ptr != ((void *) ((__INTPTR_TYPE__) 0x65))) && (offset_ptr != ((void *) ((__INTPTR_TYPE__) 0x45))))
      goto label_7;
    cursor = (void *) FUN_001825dc(value);
    if ((cursor == ((void *) ((__INTPTR_TYPE__) 0x2b))) || (cursor == ((void *) ((__INTPTR_TYPE__) 0x2d))))
    {
      scan_ptr = (void *) FUN_001825dc(value);
      if (((u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) - 0x30U)) < 10)
      {
        position_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        walk_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (position_ptr + (-0xc))));
        aux_ptr = walk_ptr + 1;
        if (((*((u32 *) (position_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (position_ptr + (-4))))))
        {
          FUN_003824ec(object2, aux_ptr);
          position_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          walk_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (position_ptr + (-0xc))));
        }
        word = gen_u8_004b3430;
        *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) position_ptr)) + ((u32) ((__UINTPTR_TYPE__) walk_ptr))))) = (s8) ((__INTPTR_TYPE__) offset_ptr);
        offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        GT_STORE_P(*((GT_PTR32(void) *) (offset_ptr + (-0xc))), (void *) aux_ptr);
        *((u32 *) (offset_ptr + (-4))) = 0;
        *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
        walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
        aux_ptr = offset_ptr + 1;
        if (((*((u32 *) (walk_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (walk_ptr + (-4))))))
        {
          FUN_003824ec(object2, aux_ptr);
          walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
        }
        word = gen_u8_004b3430;
        *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((u32) ((__UINTPTR_TYPE__) offset_ptr))))) = (s8) ((__INTPTR_TYPE__) cursor);
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        *((u32 *) (cursor + (-4))) = 0;
        GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
        *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        while (1)
        {
          offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
          aux_ptr = offset_ptr + 1;
          if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
          {
            FUN_003824ec(object2, aux_ptr);
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
            offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
          }
          word = gen_u8_004b3430;
          *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) offset_ptr))))) = (s8) ((__INTPTR_TYPE__) scan_ptr);
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          *((u32 *) (cursor + (-4))) = 0;
          GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
          scan_ptr = (void *) FUN_001825dc(value);
          if ((((u32) ((__UINTPTR_TYPE__) scan_ptr)) == (-1)) || (9 < ((u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) - 0x30U))))
            break;
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        }

        goto label_6;
      }
      goto label_8;
    }
    if (((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x30U)) < 10)
    {
      walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
      aux_ptr = scan_ptr + 1;
      if (((*((u32 *) (walk_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (walk_ptr + (-4))))))
      {
        FUN_003824ec(object2, aux_ptr);
        walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
      }
      word = gen_u8_004b3430;
      *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) offset_ptr);
      offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      *((u32 *) (offset_ptr + (-4))) = 0;
      GT_STORE_P(*((GT_PTR32(void) *) (offset_ptr + (-0xc))), (void *) aux_ptr);
      *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
      offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      while (1)
      {
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
        aux_ptr = scan_ptr + 1;
        if (((*((u32 *) (offset_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (offset_ptr + (-4))))))
        {
          FUN_003824ec(object2, aux_ptr);
          offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
        }
        word = gen_u8_004b3430;
        *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) cursor);
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
        *((u32 *) (cursor + (-4))) = 0;
        *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
        cursor = (void *) FUN_001825dc(value);
        if ((((u32) ((__UINTPTR_TYPE__) cursor)) == (-1)) || (9 < ((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x30U))))
          break;
        offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      }

      goto label_3;
    }
  }
  else
  {
    if (((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x30U)) < 10)
      goto label_4;
    if (cursor != ((void *) ((__INTPTR_TYPE__) ((s32) 0x2e))))
    {
      if (cursor != ((void *) ((__INTPTR_TYPE__) 0x22)))
      {
        fn_str_basic_string_m_replace_aux_003ebc38(object2, 0, *((u32 *) ((LocalView_p2r9g_b06_00_NestedView_001828a8_1 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0))) + (-0xc))))), 1, (s32) ((s8) ((__INTPTR_TYPE__) cursor)));
        return (s32) ((__INTPTR_TYPE__) cursor);
      }
      label_9:
      cursor = (void *) FUN_001e89c8(value);

      if (((u32) ((__UINTPTR_TYPE__) cursor)) == (-1))
      {
        return -1;
      }
      if (cursor == ((void *) ((__INTPTR_TYPE__) 0x22)))
      {
        return 0x102;
      }
      if (cursor != ((void *) ((__INTPTR_TYPE__) 0x5c)))
        goto label_10;
      cursor = (void *) FUN_001e89c8(value);
      switch ((u32) ((__UINTPTR_TYPE__) cursor))
      {
        case 0x61:
          cursor = (u8 *) ((__INTPTR_TYPE__) 7);
          goto label_11;

        case 0x62:
          word = 8;
          break;

        case 99:

        case 100:

        case 0x65:

        case 0x67:

        case 0x68:

        case 0x69:

        case 0x6a:

        case 0x6b:

        case 0x6c:

        case 0x6d:

        case 0x6f:

        case 0x70:

        case 0x71:

        case 0x73:

        case 0x75:

        default:
          if (((u32) ((__UINTPTR_TYPE__) cursor)) == (-1))
        {
          return -1;
        }
          goto label_10;

        case 0x66:
          word = 0xc;
          break;

        case 0x6e:
          word = 10;
          break;

        case 0x72:
          word = 0xd;
          break;

        case 0x74:
          word = 9;
          break;

        case 0x76:
          word = 0xb;

      }

      goto label_12;
    }
    offset_ptr = (void *) FUN_001825dc(value);
    if (9 < ((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x30U)))
    {
      FUN_001e8958(value, offset_ptr);
      fn_str_basic_string_m_replace_aux_003ebc38(object2, 0, *((u32 *) ((LocalView_p2r9g_b06_00_NestedView_001828a8_1 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0))) + (-0xc))))), 1, 0x2e);
      return 0x2e;
    }
    cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
    aux_ptr = (void *) ((__INTPTR_TYPE__) ((*((s32 *) (cursor + (-0xc)))) + 1));
    if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
    {
      FUN_003824ec(object2, aux_ptr);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
    }
    else
    {
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
    }
    *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = 0x2e;
    word = gen_u8_004b3430;
    cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
    *((u32 *) (cursor + (-4))) = 0;
    GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
    *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
    cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
    while (1)
    {
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
      aux_ptr = scan_ptr + 1;
      if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
      {
        FUN_003824ec(object2, aux_ptr);
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
      }
      word = gen_u8_004b3430;
      *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) offset_ptr);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      *((u32 *) (cursor + (-4))) = 0;
      GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
      *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
      offset_ptr = (void *) FUN_001825dc(value);
      if ((((u32) ((__UINTPTR_TYPE__) offset_ptr)) == (-1)) || (9 < ((u32) (((s32) ((__INTPTR_TYPE__) offset_ptr)) - 0x30U))))
        break;
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
    }

    if ((offset_ptr != ((void *) ((__INTPTR_TYPE__) 0x65))) && (offset_ptr != ((void *) ((__INTPTR_TYPE__) 0x45))))
      goto label_7;
    cursor = (void *) FUN_001825dc(value);
    if ((cursor == ((void *) ((__INTPTR_TYPE__) 0x2b))) || (cursor == ((void *) ((__INTPTR_TYPE__) 0x2d))))
    {
      scan_ptr = (void *) FUN_001825dc(value);
      if (((u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) - 0x30U)) < 10)
      {
        position_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        walk_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (position_ptr + (-0xc))));
        aux_ptr = walk_ptr + 1;
        if (((*((u32 *) (position_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (position_ptr + (-4))))))
        {
          FUN_003824ec(object2, aux_ptr);
          position_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          walk_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (position_ptr + (-0xc))));
        }
        word = gen_u8_004b3430;
        *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) position_ptr)) + ((u32) ((__UINTPTR_TYPE__) walk_ptr))))) = (s8) ((__INTPTR_TYPE__) offset_ptr);
        offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        GT_STORE_P(*((GT_PTR32(void) *) (offset_ptr + (-0xc))), (void *) aux_ptr);
        *((u32 *) (offset_ptr + (-4))) = 0;
        *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
        walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
        aux_ptr = offset_ptr + 1;
        if (((*((u32 *) (walk_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (walk_ptr + (-4))))))
        {
          FUN_003824ec(object2, aux_ptr);
          walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
        }
        word = gen_u8_004b3430;
        *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((u32) ((__UINTPTR_TYPE__) offset_ptr))))) = (s8) ((__INTPTR_TYPE__) cursor);
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        *((u32 *) (cursor + (-4))) = 0;
        GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
        *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        while (1)
        {
          offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
          aux_ptr = offset_ptr + 1;
          if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
          {
            FUN_003824ec(object2, aux_ptr);
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
            offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
          }
          word = gen_u8_004b3430;
          *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) offset_ptr))))) = (s8) ((__INTPTR_TYPE__) scan_ptr);
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          *((u32 *) (cursor + (-4))) = 0;
          GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
          scan_ptr = (void *) FUN_001825dc(value);
          if ((((u32) ((__UINTPTR_TYPE__) scan_ptr)) == (-1)) || (9 < ((u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) - 0x30U))))
            break;
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        }

        goto label_6;
      }
      label_8:
      FUN_61ae_001e8958(value, scan_ptr);

    }
    else
      if (((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x30U)) < 10)
    {
      walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
      aux_ptr = scan_ptr + 1;
      if (((*((u32 *) (walk_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (walk_ptr + (-4))))))
      {
        FUN_003824ec(object2, aux_ptr);
        walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (walk_ptr + (-0xc))));
      }
      word = gen_u8_004b3430;
      *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) offset_ptr);
      offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      *((u32 *) (offset_ptr + (-4))) = 0;
      GT_STORE_P(*((GT_PTR32(void) *) (offset_ptr + (-0xc))), (void *) aux_ptr);
      *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
      offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      while (1)
      {
        scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
        aux_ptr = scan_ptr + 1;
        if (((*((u32 *) (offset_ptr + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (offset_ptr + (-4))))))
        {
          FUN_003824ec(object2, aux_ptr);
          offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
          scan_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (offset_ptr + (-0xc))));
        }
        word = gen_u8_004b3430;
        *((s8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))))) = (s8) ((__INTPTR_TYPE__) cursor);
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
        GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
        *((u32 *) (cursor + (-4))) = 0;
        *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = word;
        cursor = (void *) FUN_001825dc(value);
        if ((((u32) ((__UINTPTR_TYPE__) cursor)) == (-1)) || (9 < ((u32) (((s32) ((__INTPTR_TYPE__) cursor)) - 0x30U))))
          break;
        offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      }

      goto label_3;
    }
  }
  FUN_001e8958(value, cursor);
  label_7:
  FUN_61ae_001e8958(value, offset_ptr);

  return 0x101;
  label_10:
  if (cursor != 0)
  {
    label_11:
    word = (u8) ((__UINTPTR_TYPE__) cursor);

    label_12:
    cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);

    aux_ptr = (void *) ((__INTPTR_TYPE__) ((*((s32 *) (cursor + (-0xc)))) + 1));
    if (((*((u32 *) (cursor + (-8)))) < ((u32) ((__UINTPTR_TYPE__) aux_ptr))) || (0 < (*((s32 *) (cursor + (-4))))))
    {
      FUN_003824ec(object2, aux_ptr);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
      offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
    }
    else
    {
      offset_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + (-0xc))));
    }
    *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) offset_ptr))))) = word;
    cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_NestedView_001828a8_1, object2->ptr_0);
    *((u32 *) (cursor + (-4))) = 0;
    GT_STORE_P(*((GT_PTR32(void) *) (cursor + (-0xc))), (void *) aux_ptr);
    *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr))))) = gen_u8_004b3430;
  }

  goto label_9;
}
/* gt-local-literal: compiler-generated switch jump table */
