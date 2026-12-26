/* GT PSP EBOOT 0x00177800 - leaf helper */
#include "p2r9g_b05_00.h"
void fn_str_mwatcher_00177800(Arg0Object_1dd750 *value)
{
  Frame_00177800 frame;
  LocalView_p2r9g_b05_00_00177800_ptr *object_ptr;
  void *aux_ptr;
  void *cursor;
  u32 *scan_ptr;
  LocalView_p2r9g_b05_00_00177800_ptr3 *item_ptr;
  u32 *temp_ptr;
  void *walk_ptr;
  LocalView_p2r9g_b05_00_00177800_ptr5 *node_ptr;
  LocalView_p2r9g_b05_00_00177800_ptr6 *record_ptr;
  LocalView_p2r9g_b05_00_00177800_ptr7 *owner_ptr;
  owner_ptr = (void *) (&value->ptr_184);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr3, value->ptr_184);
  object_ptr = (void *) (&frame.slot_3c);
  GT_STORE_P(frame.slot_3c , (void *) (&frame.slot_3c));
  GT_STORE_P(frame.slot_38 , (void *) (&frame.slot_3c));
  if (((void *) owner_ptr) != item_ptr)
  {
    record_ptr = ((void *) value) + 0x18c;
    do
    {
      thunk_FUN_00257a78(&frame.slot_40, ((void *) item_ptr) + 8);
      walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr3, owner_ptr->ptr_0);
      FUN_00358094(walk_ptr);
      FUN_4202_002579ec((void *) (((u8 *) walk_ptr) + 8));
      thunk_FUN_2d65_00257c54(walk_ptr, 0xc, 4);
      walk_ptr = (void *) FUN_00257c20(0xc, 4);
      if (((void *) (((u8 *) walk_ptr) + 8)) != 0)
      {
        thunk_FUN_b3b3_0016fdb0((void *) (((u8 *) walk_ptr) + 8), &frame.slot_40);
      }
      FUN_00358078(walk_ptr, record_ptr);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr3, frame.slot_40);
      if (GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr3, frame.slot_40) == 0)
      {
        FUN_00257b7c(gen_str_0049f2c0);
      }
      walk_ptr = (void *) FUN_0016fc2c(item_ptr);
      if (walk_ptr == 0)
      {
        temp_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
      }
      else
      {
        do
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr3, frame.slot_40);
          if (GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr3, frame.slot_40) == 0)
          {
            FUN_00257b7c(gen_str_0049f2c0);
          }
          walk_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00177800_1, GT_LOAD_P(Vtable_00177800_ptr3, item_ptr->ptr_0)->ptr_10c)(item_ptr));
          if (walk_ptr == 0)
          {
            temp_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
            goto label_1;
          }
          FUN_001776e4(value);
          temp_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
          walk_ptr = (void *) GT_LOAD_P(void, value->voidptr_80);
          if (((void *) temp_ptr) == record_ptr)
            goto label_2;
          aux_ptr = ((u8 *) walk_ptr) + (-1);
          walk_ptr = ((u8 *) walk_ptr) + 0x1e;
          if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
          {
            walk_ptr = aux_ptr;
          }
          cursor = (void *) ((__INTPTR_TYPE__) GenSrem((s32) ((__INTPTR_TYPE__) aux_ptr), 0x20));
          scan_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_7c)) + ((((u32) ((__UINTPTR_TYPE__) walk_ptr)) >> 5) * 4));
          if (((s32) ((__INTPTR_TYPE__) cursor)) < 0)
          {
            cursor = cursor + 0x20;
            scan_ptr = (u32 *) (((u8 *) scan_ptr) + (-4));
          }
          if (((1 << (((u32) ((__UINTPTR_TYPE__) cursor)) & 0x1f)) & (*scan_ptr)) == 0)
            goto label_1;
          walk_ptr = (void *) FUN_00316844();
        }
        while (walk_ptr == 0);
        temp_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
      }
      label_1:
      if (((void *) temp_ptr) == record_ptr)
      {
        walk_ptr = (void *) GT_LOAD_P(void, value->voidptr_80);
      }
      else
      {
        walk_ptr = (void *) GT_LOAD_P(void, value->voidptr_190);
        FUN_00358094(walk_ptr);
        FUN_4202_002579ec((void *) (((u8 *) walk_ptr) + 8));
        thunk_FUN_2d65_00257c54(walk_ptr, 0xc, 4);
        walk_ptr = (void *) FUN_00257c20(0xc, 4);
        if (((void *) (((u8 *) walk_ptr) + 8)) != 0)
        {
          thunk_FUN_b3b3_0016fdb0((void *) (((u8 *) walk_ptr) + 8), &frame.slot_40);
        }
        FUN_00358078(walk_ptr, &frame.slot_3c);
        walk_ptr = (void *) GT_LOAD_P(void, value->voidptr_80);
      }

      label_2:
      aux_ptr = ((u8 *) walk_ptr) + (-1);

      walk_ptr = ((u8 *) walk_ptr) + 0x1e;
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
      {
        walk_ptr = aux_ptr;
      }
      cursor = (void *) ((__INTPTR_TYPE__) GenSrem((s32) ((__INTPTR_TYPE__) aux_ptr), 0x20));
      scan_ptr = GT_LOAD_P(void, value->voidptr_7c) + ((((u32) ((__UINTPTR_TYPE__) walk_ptr)) >> 5) * 4);
      if (((s32) ((__INTPTR_TYPE__) cursor)) < 0)
      {
        cursor = cursor + 0x20;
        scan_ptr = scan_ptr + (-1);
      }
      if ((((1 << (((u32) ((__UINTPTR_TYPE__) cursor)) & 0x1f)) & (*scan_ptr)) == 0) || ((walk_ptr = (void *) FUN_00316844(), walk_ptr != 0)))
      {
        FUN_002579ec(&frame.slot_40);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr, frame.slot_3c);
        break;
      }
      FUN_002579ec(&frame.slot_40);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr3, owner_ptr->ptr_0);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr, frame.slot_3c);
    }
    while (((void *) owner_ptr) != item_ptr);
  }
  for (; ((void *) (&frame.slot_3c)) != ((void *) object_ptr); object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr, object_ptr->ptr_0))
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00177800_ptr5, object_ptr->ptr_8);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049f2c0);
    }
    if (((u8) node_ptr->s8_14) == '\0')
    {
      walk_ptr = (void *) FUN_00257c20(0xc, 4);
      if (((__UINTPTR_TYPE__) (walk_ptr + 8)) != 0)
      {
        thunk_FUN_b3b3_0016fdb0(walk_ptr + 8, &object_ptr->ptr_8);
      }
      FUN_00358078(walk_ptr, owner_ptr);
    }
  }

  FUN_003e9dc4(&frame.slot_3c);
  return;
}
