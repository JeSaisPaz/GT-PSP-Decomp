/* GT PSP EBOOT 0x00212708 - leaf helper */
#include "p2r9g_b08_00.h"
u32 p2r9g_p2r9g_b08_00_00212708(Arg0Object_d1a4cf *object, Arg1Object_9e36ad *object2, Arg2Object_9677c8 *value3)
{
  Frame_00212708 frame;
  u32 offset;
  s32 *aux_ptr;
  LocalView_p2r9g_b08_00_00212708_ptr4 *object_ptr;
  LocalView_p2r9g_b08_00_00212708_tmp2 *item_ptr;
  void *temp_ptr;
  u32 word;
  void *call_ptr;
  LocalView_p2r9g_b08_00_00212708_ptr3 *node_ptr;
  LocalView_p2r9g_b08_00_00212708_ptr4 *record_ptr;
  s32 *data_ptr;
  void *work_ptr;
  void *state_ptr;
  object->f32_c = value3->f32_124;
  object->u8_10 = (s8) ((value3->u32_138 & 0xf) >> 3);
  object->u8_11 = (s8) ((value3->u32_138 & 0x1f) >> 4);
  item_ptr = (void *) FUN_0019f18c(value3);
  GT_STORE_P(object->ptr_34 , (void *) ((void *) item_ptr));
  item_ptr = (void *) FUN_0019f130(value3);
  if (item_ptr == 0)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, object2->ptr_0);
  }
  else
  {
    if ((item_ptr->u32_e0 & 0x2000000) == 0)
    {
      do
      {
        item_ptr = (void *) FUN_00161ce0((void *) item_ptr);
        if (item_ptr == 0)
          goto label_1;
      }
      while ((item_ptr->u32_e0 & 0x2000000) == 0);
      GT_STORE_P(object->ptr_38 , (void *) ((void *) item_ptr));
    }
    else
    {
      GT_STORE_P(object->ptr_38 , (void *) ((void *) item_ptr));
    }
    label_1:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, object2->ptr_0);

  }
  FUN_00411e8c(object2, item_ptr, GT_LOAD_P(u32, object2->ptr_4));
  FUN_00165b98(value3, &frame.slot_128, &frame.slot_124, 0, 0);
  /* FUN_00165b98 stores two floats; 0x211f08 takes them in $f12/$f13 */
  FUN_00211f08(GenBitsF32(frame.slot_128), GenBitsF32(frame.slot_124), object, object2, value3, 0);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, object2->ptr_0);
  work_ptr = (void *) GT_LOAD_P(u32, object2->ptr_4);
  if (item_ptr == work_ptr)
  {
    word = 0;
  }
  else
  {
    frame.slot_68 = object->f32_20;
    frame.slot_58 = object->f32_30;
    frame.slot_70 = object->f32_18;
    frame.slot_6c = object->f32_1c;
    frame.slot_60 = object->f32_28;
    frame.slot_5c = object->f32_2c;
    frame.slot_74 = object->f32_14;
    frame.slot_64 = object->f32_24;
    frame.slot_78 = (u8) object->u8_10;
    frame.slot_84 = object->f32_4;
    frame.slot_80 = object->f32_8;
    frame.slot_7c = object->f32_c;
    frame.slot_77 = object->u8_11;
    frame.slot_54 = object->s32_34;
    frame.slot_88 = object->s32_0;
    frame.slot_50 = object->s32_38;
    offset = (object->s32_40 - object->s32_3c) & 0xfffffff0;
    state_ptr = 0;
    frame.slot_4c = 0;
    frame.slot_48 = 0;
    frame.slot_44 = 0;
    frame.slot_4c = FUN_2dd3_00257c20(offset, 4);
    frame.slot_44 = frame.slot_4c + offset;
    frame.slot_48 = frame.slot_4c;
    frame.slot_48 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object->voidptr_3c), GT_LOAD_P(void, object->voidptr_40), frame.slot_4c, frame.slot_12b);
    call_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) ((((u8 *) work_ptr) - ((u8 *) item_ptr)) >> 2) * 0xba2e8ba3u))));
    frame.slot_40 = object->s32_48;
    if (call_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      state_ptr = 0;
      do
      {
        call_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 1));
        state_ptr = ((u8 *) state_ptr) + 1;
      }
      while (call_ptr != ((void *) ((__INTPTR_TYPE__) 1)));
      state_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) state_ptr)) * 2));
    }
    frame.slot_d0 = frame.slot_84;
    frame.slot_cc = frame.slot_80;
    frame.slot_c8 = frame.slot_7c;
    offset = (frame.slot_48 - frame.slot_4c) & 0xfffffff0;
    frame.slot_bc = frame.slot_70;
    frame.slot_c0 = frame.slot_74;
    frame.slot_d4 = frame.slot_88;
    frame.slot_b8 = frame.slot_6c;
    frame.slot_b4 = frame.slot_68;
    frame.slot_c4 = frame.slot_78;
    frame.slot_c3 = frame.slot_77;
    frame.slot_b0 = frame.slot_64;
    frame.slot_ac = frame.slot_60;
    frame.slot_a0 = frame.slot_54;
    frame.slot_a8 = frame.slot_5c;
    frame.slot_a4 = frame.slot_58;
    frame.slot_9c = frame.slot_50;
    frame.slot_98 = 0;
    frame.slot_94 = 0;
    frame.slot_90 = 0;
    frame.slot_98 = FUN_2dd3_00257c20(offset, 4);
    frame.slot_90 = frame.slot_98 + offset;
    frame.slot_94 = frame.slot_98;
    frame.slot_94 = FUN_00411f9c(frame.slot_4c, frame.slot_48, frame.slot_98, &frame.slot_12c);
    frame.slot_8c = frame.slot_40;
    FUN_00414650(item_ptr, work_ptr, state_ptr, &frame.slot_d4);
    FUN_003f1b28(frame.slot_98, frame.slot_94, &frame.slot_12d);
    if (frame.slot_98 != 0)
    {
      thunk_FUN_00331254(frame.slot_98, ((frame.slot_90 - frame.slot_98) >> 4) << 4, 4);
    }
    frame.slot_11c = frame.slot_84;
    frame.slot_118 = frame.slot_80;
    frame.slot_114 = frame.slot_7c;
    offset = (frame.slot_48 - frame.slot_4c) & 0xfffffff0;
    frame.slot_108 = frame.slot_70;
    frame.slot_10c = frame.slot_74;
    frame.slot_120 = frame.slot_88;
    frame.slot_104 = frame.slot_6c;
    frame.slot_100 = frame.slot_68;
    frame.slot_110 = frame.slot_78;
    frame.slot_10f = frame.slot_77;
    frame.slot_fc = frame.slot_64;
    frame.slot_f8 = frame.slot_60;
    frame.slot_ec = frame.slot_54;
    frame.slot_f4 = frame.slot_5c;
    frame.slot_f0 = frame.slot_58;
    frame.slot_e8 = frame.slot_50;
    frame.slot_e4 = 0;
    frame.slot_e0 = 0;
    frame.slot_dc = 0;
    frame.slot_e4 = FUN_2dd3_00257c20(offset, 4);
    frame.slot_dc = frame.slot_e4 + offset;
    frame.slot_e0 = frame.slot_e4;
    frame.slot_e0 = FUN_00411f9c(frame.slot_4c, frame.slot_48, frame.slot_e4, &frame.slot_12e);
    frame.slot_d8 = frame.slot_40;
    FUN_00412f58(item_ptr, work_ptr, &frame.slot_120);
    FUN_003f1b28(frame.slot_e4, frame.slot_e0, &frame.slot_12f);
    if (frame.slot_e4 != 0)
    {
      thunk_FUN_00331254(frame.slot_e4, ((frame.slot_dc - frame.slot_e4) >> 4) << 4, 4);
    }
    FUN_003f1b28(frame.slot_4c, frame.slot_48, &frame.slot_130);
    if (frame.slot_4c != 0)
    {
      thunk_FUN_00331254(frame.slot_4c, ((frame.slot_44 - frame.slot_4c) >> 4) << 4, 4);
    }
    item_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    if (item_ptr == 0)
    {
      work_ptr = (void *) GT_LOAD_P(void, object->voidptr_34);
      call_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, object2->ptr_0)->voidptr_0);
    }
    else
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, object2->ptr_0);
      data_ptr = (void *) GT_LOAD_P(u32, object2->ptr_4);
      if (((void *) record_ptr) == data_ptr)
      {
        work_ptr = (void *) GT_LOAD_P(void, object->voidptr_34);
        node_ptr = (void *) record_ptr;
      }
      else
      {
        work_ptr = (void *) GT_LOAD_P(void, object->voidptr_34);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, record_ptr->ptr_0);
        aux_ptr = (void *) record_ptr;
        node_ptr = ((void *) record_ptr) + 0x2c;
        object_ptr = ((void *) record_ptr) + 0x2c;
        while (work_ptr != item_ptr)
        {
          if (((void *) data_ptr) == node_ptr)
            goto label_2;
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, object_ptr->ptr_0);
          aux_ptr = (void *) node_ptr;
          node_ptr = ((void *) node_ptr) + 0x2c;
          object_ptr = ((void *) object_ptr) + 0x2c;
        }

        node_ptr = (LocalView_p2r9g_b08_00_00212708_ptr3 *) (((u8 *) aux_ptr) + 44);
        if (((void *) node_ptr) == data_ptr)
        {
          node_ptr = (void *) record_ptr;
        }
      }
      label_2:
      if (((void *) data_ptr) == node_ptr)
      {
        call_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, record_ptr->ptr_0);
      }
      else
      {
        call_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }

    }
    else
    {
      call_ptr = 0;
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
      {
        call_ptr = (void *) GT_LOAD_P(u32, object2->ptr_4);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, object2->ptr_0);
        work_ptr = (void *) GT_LOAD_P(void, object->voidptr_34);
        if (call_ptr == item_ptr)
        {
          temp_ptr = item_ptr;
        }
        else
        {
          record_ptr = (void *) (((u8 *) call_ptr) + (-0x2c));
          temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, record_ptr->ptr_0);
          state_ptr = call_ptr;
          while (1)
          {
            state_ptr = ((u8 *) state_ptr) + (-0x2c);
            record_ptr = ((void *) record_ptr) + (-44);
            if (temp_ptr == work_ptr)
              break;
            if (state_ptr == item_ptr)
              goto label_3;
            temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00212708_tmp2, record_ptr->ptr_0);
          }

          temp_ptr = call_ptr;
          if (state_ptr != item_ptr)
          {
            label_3:
            temp_ptr = state_ptr;

          }
        }
        if (item_ptr == temp_ptr)
        {
          call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) call_ptr) + (-0x2c))));
        }
        else
        {
          call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) temp_ptr) + (-0x2c))));
        }
      }
      else
      {
        work_ptr = (void *) GT_LOAD_P(void, object->voidptr_34);
      }
    }
    if (call_ptr == work_ptr)
    {
      word = 0;
    }
    else
    {
      FUN_0019f01c(value3, (void *) call_ptr);
      word = 1;
    }
  }
  return word;
}
