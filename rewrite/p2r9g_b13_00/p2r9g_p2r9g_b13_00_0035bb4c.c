/* GT PSP EBOOT 0x0035bb4c - leaf helper */
#include "p2r9g_b13_00.h"
Arg0Object_bbb23d *p2r9g_p2r9g_b13_00_0035bb4c(Arg0Object_bbb23d *object, u8 *object2, u8 *value3, void *value4)
{
  Frame_0035bb4c frame;
  s32 *aux_ptr;
  u8 *temp_ptr;
  void *cursor;
  LocalView_p2r9g_b13_00_0035bb4c_tmp2 *object_ptr;
  u8 *call_ptr;
  void *data_ptr;
  void *scan_ptr;
  LocalView_p2r9g_b13_00_0035bb4c_ptr4 *item_ptr;
  GT_STORE_P(object->ptr_4 , 0);
  FUN_00451fdc(frame.slot_30, object, 1);
  data_ptr = 0;
  if (frame.slot_30[0] != '\0')
  {
    item_ptr = (void *) GT_LOAD_P(s32, *((GT_PTR32(s32) *) (void *) ((((u8 *) object) + (*((s32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, object->ptr_0)) + (-0xc))))) + 0x78)));
    if (((void *) ((void *) GT_LOAD_P(u8, item_ptr->ptr_c))) <= ((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8)))
      goto label_1;
    scan_ptr = (void *) ((__INTPTR_TYPE__) ((u32) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8)->u8_0));
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, object->ptr_4);
    label_2:
    cursor = ((void *) object_ptr) + 1;

    if (cursor < ((void *) value3))
    {
      while (1)
      {
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 0xffffffff)))
        {
          data_ptr = (void *) ((__INTPTR_TYPE__) 2);
          goto label_3;
        }
        if (value4 == scan_ptr)
        {
          scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8);
          goto label_4;
        }
        GT_STORE_P(frame.slot_2c , (LocalView_p2r9g_b13_00_0035bb4c_tmp2 *) ((__INTPTR_TYPE__) ((value3 - ((u8 *) object_ptr)) + (-1))));
        ((u32 *) frame.slot_28)[0] = (u32) (((u8 *) GT_LOAD_P(u8, item_ptr->ptr_c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8)));
        aux_ptr = (void *) frame.slot_28;
        if (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, frame.slot_2c))) < ((u32 *) frame.slot_28)[0])
        {
          aux_ptr = (void *) (&frame.slot_2c);
        }
        cursor = (void *) ((__INTPTR_TYPE__) (*aux_ptr));
        if (((s32) (((u32) ((__UINTPTR_TYPE__) cursor)))) < 2)
        {
          *object2 = (s8) ((__INTPTR_TYPE__) scan_ptr);
          object2 = object2 + 1;
          call_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8);
          temp_ptr = (void *) GT_LOAD_P(u8, item_ptr->ptr_c);
          GT_STORE_P(object->ptr_4 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, object->ptr_4)) + 1));
          if (call_ptr < temp_ptr)
          {
            data_ptr = (void *) ((__INTPTR_TYPE__) ((u32) (*call_ptr)));
            GT_STORE_P(item_ptr->ptr_8 , (void *) (call_ptr + 1));
          }
          else
          {
            data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0035bb4c_1, GT_LOAD_P(Vtable_0035bb4c_ptr4, item_ptr->ptr_0)->ptr_28)(item_ptr));
          }
          scan_ptr = (void *) ((__INTPTR_TYPE__) 0xffffffff);
          if (data_ptr != ((void *) ((__INTPTR_TYPE__) 0xffffffff)))
          {
            if (((void *) ((void *) GT_LOAD_P(u8, item_ptr->ptr_c))) <= ((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8)))
            {
              scan_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0035bb4c_1, GT_LOAD_P(Vtable_0035bb4c_ptr4, item_ptr->ptr_0)->ptr_24)(item_ptr));
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, object->ptr_4);
              goto label_2;
            }
            scan_ptr = (void *) ((__INTPTR_TYPE__) ((u32) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8)->u8_0));
          }
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, object->ptr_4);
          goto label_2;
        }
        object_ptr = (void *) FUN_9a3e_00375998(GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8), (s32) ((s8) ((__INTPTR_TYPE__) value4)), cursor);
        if (object_ptr != 0)
        {
          cursor = (void *) ((__INTPTR_TYPE__) (((u8 *) ((u8 *) object_ptr)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8))));
        }
        FUN_b23f_00375a88(object2, GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8), cursor);
        temp_ptr = (void *) GT_LOAD_P(u8, item_ptr->ptr_c);
        call_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8)) + (u32) (__UINTPTR_TYPE__) cursor)));
        object_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, object->ptr_4))) + cursor;
        object2 = ((u32) ((__UINTPTR_TYPE__) object2)) + cursor;
        GT_STORE_P(item_ptr->ptr_8 , (void *) call_ptr);
        GT_STORE_P(object->ptr_4 , (void *) object_ptr);
        if (temp_ptr <= call_ptr)
          break;
        cursor = ((void *) object_ptr) + 1;
        scan_ptr = (void *) ((__INTPTR_TYPE__) ((u32) (*call_ptr)));
        if (((void *) value3) <= cursor)
          goto label_5;
      }

      label_1:
      scan_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0035bb4c_1, GT_LOAD_P(Vtable_0035bb4c_ptr4, item_ptr->ptr_0)->ptr_24)(item_ptr));

      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, object->ptr_4);
      goto label_2;
    }
    label_5:
    data_ptr = (void *) ((__INTPTR_TYPE__) 2);

    if ((scan_ptr != ((void *) ((__INTPTR_TYPE__) 0xffffffff))) && ((data_ptr = (void *) ((__INTPTR_TYPE__) 4), value4 == scan_ptr)))
    {
      scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, item_ptr->ptr_8);
      label_4:
      data_ptr = (void *) GT_LOAD_P(u8, item_ptr->ptr_c);

      GT_STORE_P(object->ptr_4 , (void *) cursor);
      if (scan_ptr < data_ptr)
      {
        data_ptr = 0;
        GT_STORE_P(item_ptr->ptr_8 , (void *) (scan_ptr + 1));
      }
      else
      {
        GT_LOAD_FN(Vcall_0035bb4c_1, GT_LOAD_P(Vtable_0035bb4c_ptr4, item_ptr->ptr_0)->ptr_28)(item_ptr);
        data_ptr = 0;
      }
    }
  }
  label_3:
  if (value3 != 0)
  {
    *object2 = 0;
  }

  if (GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, object->ptr_4) == 0)
  {
    data_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) data_ptr)) | 4));
  }
  else
    if (data_ptr == 0)
  {
    return object;
  }
  object_ptr = (LocalView_p2r9g_b13_00_0035bb4c_tmp2 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object)) + (*((s32 *) ((void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_00_0035bb4c_tmp2, object->ptr_0))) + (-0xc))))))));
  fn_str_basic_ios_clear_00450cfc(object_ptr, object_ptr->u32_14 | ((u32) ((__UINTPTR_TYPE__) data_ptr)));
  return object;
}
