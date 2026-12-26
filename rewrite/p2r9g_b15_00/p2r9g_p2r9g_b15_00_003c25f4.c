/* GT PSP EBOOT 0x003c25f4 - leaf helper */
#include "p2r9g_b15_00.h"
u32 p2r9g_p2r9g_b15_00_003c25f4(Arg0Object_7f8635 *value, Arg1Object_4a52b8 *object2, Arg2Object_a8dd4c *object3, s32 value4)
{
  Frame_003c25f4 frame;
  s8 word;
  u8 data_word;
  u8 field_value;
  u8 raw_word;
  u8 bits;
  u8 code_word;
  u8 token;
  u8 payload;
  u8 raw_value;
  void *aux_ptr;
  LocalView_p2r9g_b15_00_003c25f4_ptr *object_ptr;
  u32 *temp_ptr;
  LocalView_p2r9g_b15_00_003c25f4_tmp2 *item_ptr;
  void *call_ptr;
  LocalView_p2r9g_b15_00_003c25f4_ptr3 *node_ptr;
  u8 *data_ptr;
  LocalView_p2r9g_b15_00_003c25f4_ptr5 *record_ptr;
  void *cursor;
  void *work_ptr;
  if (value4 < 0x10000)
  {
    aux_ptr = 0;
    switch (value4)
    {
      case 0:
        goto label_1;

      case 1:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
        code_word = node_ptr->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (&node_ptr->u8_1));
        token = node_ptr->u8_1;
        GT_STORE_P(object2->ptr_0 , (void *) (&node_ptr->u8_2));
        payload = node_ptr->u8_2;
        GT_STORE_P(object2->ptr_0 , (void *) (&node_ptr->u8_3));
        work_ptr = (void *) ((__INTPTR_TYPE__) ((((u32) ((u16) ((((u32) (((u32) node_ptr->u8_3) & 255)) << 8) | (((u32) payload) & 255)))) << 16) | ((u16) ((((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255)))));
        GT_STORE_P(object2->ptr_0 , (void *) (&node_ptr->u8_4));
        if (work_ptr != 0)
      {
        if (((s32) ((__INTPTR_TYPE__) work_ptr)) < 0x10000)
        {
          if (((u32) ((__UINTPTR_TYPE__) work_ptr)) < 0x10)
          {
            aux_ptr = (void *) FUN_003b8044(work_ptr);
          }
          else
          {
            aux_ptr = 0;
          }
        }
        else
        {
          item_ptr = (LocalView_p2r9g_b15_00_003c25f4_tmp2 *) (((u8 *) work_ptr) - 0x10000);
          if (((s32) ((__UINTPTR_TYPE__) item_ptr)) < 0)
          {
            aux_ptr = 0;
          }
          else
          {
            aux_ptr = 0;
            if (((u32) ((__UINTPTR_TYPE__) item_ptr)) < (((s32) ((u32) ((value->s32_c - value->s32_8) >> 2) * 0xcccccccdu))))
            {
              record_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_8)) + (((s32) ((__INTPTR_TYPE__) item_ptr)) * 0x14));
              if (record_ptr == 0)
              {
                aux_ptr = 0;
              }
              else
              {
                aux_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
              }
            }
          }
        }
        object_ptr = (void *) FUN_00315030(aux_ptr);
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        item_ptr = (void *) FUN_003c0eb4();
        cursor = 0;
        if (call_ptr == item_ptr)
        {
          cursor = (void *) GT_LOAD_P(void, object3->voidptr_4);
        }
        if ((object_ptr == 0) || (cursor == 0))
        {
          GT_STORE_P(frame.slot_44[0] , 0);
          GT_STORE_P(frame.slot_44[1] , 0);
          frame.slot_3c = 0;
          p2r9g_p2r9g_b15_00_003c25f4(value, object2, (void *) frame.slot_44, (s32) ((__INTPTR_TYPE__) work_ptr));
          FUN_00314a98(frame.slot_44);
          return 0;
        }
        GT_LOAD_FN(Vcall_003c25f4_2, GT_LOAD_P(Vtable_003c25f4_ptr, object_ptr->ptr_0)->ptr_8)(frame.slot_50, object_ptr);
        FUN_00314c3c(frame.slot_50, cursor);
        FUN_00314a98(frame.slot_50);
        GT_LOAD_FN(Vcall_003c25f4_3, GT_LOAD_P(Vtable_003c25f4_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_44, object_ptr, cursor);
        p2r9g_p2r9g_b15_00_003c25f4(value, object2, (void *) frame.slot_44, (s32) ((__INTPTR_TYPE__) work_ptr));
        FUN_00314a98(frame.slot_44);
        return 0;
      }

      case 2:
        aux_ptr = 0;
        break;

      case 3:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
        code_word = node_ptr->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (&node_ptr->u8_1));
        token = node_ptr->u8_1;
        GT_STORE_P(object2->ptr_0 , (void *) (&node_ptr->u8_2));
        payload = node_ptr->u8_2;
        GT_STORE_P(object2->ptr_0 , (LocalView_p2r9g_b15_00_003c25f4_ptr3 *) (((u8 *) node_ptr) + 3));
        raw_value = node_ptr->u8_3;
        GT_STORE_P(object2->ptr_0 , (LocalView_p2r9g_b15_00_003c25f4_ptr3 *) (((u8 *) node_ptr) + 4));
        call_ptr = (void *) ((__INTPTR_TYPE__) ((((u32) ((u16) ((((u32) (((u32) raw_value) & 255)) << 8) | (((u32) payload) & 255)))) << 16) | ((u16) ((((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255)))));
        FUN_003b9380(frame.slot_44, call_ptr, 0, &frame.slot_7e);
        item_ptr = 0;
        if (call_ptr != 0)
      {
        do
        {
          if ((*((s32 *) (((LocalView_p2r9g_b15_00_003c25f4_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_tmp2, frame.slot_44[0]) + (-4)))))) < 0)
          {
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
          }
          else
          {
            FUN_003abf30(frame.slot_44);
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
          }
          data_ptr = (void *) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + (u8 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_tmp2, frame.slot_44[0]));
          item_ptr = (LocalView_p2r9g_b15_00_003c25f4_tmp2 *) (((u8 *) item_ptr) + 1);
          code_word = node_ptr->u8_0;
          GT_STORE_P(object2->ptr_0 , (LocalView_p2r9g_b15_00_003c25f4_ptr3 *) (((u8 *) node_ptr) + 1));
          *data_ptr = code_word;
        }
        while (call_ptr != item_ptr);
      }
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        item_ptr = (void *) FUN_003c0d2c();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) GT_LOAD_P(void, object3->voidptr_0))->ptr_0)->ptr_20)(GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, frame.slot_44);
      }
      else
      {
        FUN_00470a68(&frame.slot_64, GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_tmp2, frame.slot_44[0]), frame.slot_7a);
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        item_ptr = (void *) FUN_003c0ba4();
        if (call_ptr == item_ptr)
        {
          GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) GT_LOAD_P(void, object3->voidptr_0))->ptr_0)->ptr_20)(GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_64);
        }
        if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_tmp2, frame.slot_64), gen_arru8_00573498))
        {
          thunk_FUN_00360654(((LocalView_p2r9g_b15_00_003c25f4_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_tmp2, frame.slot_64) + (-0xc))), &frame.slot_7f);
        }
      }
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
        if (((void *) (((LocalView_p2r9g_b15_00_003c25f4_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_tmp2, frame.slot_44[0]) + (-0xc))))) != gen_arru8_00571298)
      {
        if (gt_gen_xadd_0035c804(((LocalView_p2r9g_b15_00_003c25f4_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_tmp2, frame.slot_44[0]) + (-4))), 0xffffffff) < 1)
        {
          thunk_FUN_00331254(((LocalView_p2r9g_b15_00_003c25f4_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_tmp2, frame.slot_44[0]) + (-0xc))), &frame.slot_80);
          aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
        }
        else
        {
          aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
        }
      }
        break;

      case 4:
        frame.slot_7b = GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0)->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (GT_LOAD_P(u8, object2->ptr_0) + 1));
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        item_ptr = (void *) FUN_003c0a2c();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) GT_LOAD_P(void, object3->voidptr_0))->ptr_0)->ptr_20)(GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_7b);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
        break;

      case 5:
        frame.slot_7c = GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0)->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (GT_LOAD_P(u8, object2->ptr_0) + 1));
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        item_ptr = (void *) FUN_003c08b4();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) GT_LOAD_P(void, object3->voidptr_0))->ptr_0)->ptr_20)(GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_7c);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
        break;

      case 6:
        frame.slot_7d = GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0)->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (GT_LOAD_P(u8, object2->ptr_0) + 1));
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        item_ptr = (void *) FUN_003c073c();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) GT_LOAD_P(void, object3->voidptr_0))->ptr_0)->ptr_20)(GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_7d);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
        break;

      case 7:
        word = GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0)->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (GT_LOAD_P(u8, object2->ptr_0) + 1));
        FUN_00315e84(object3, (s32) word);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
        break;

      case 8:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
        code_word = node_ptr->u8_0;
        GT_STORE_P(object2->ptr_0 , (LocalView_p2r9g_b15_00_003c25f4_ptr3 *) (((u8 *) node_ptr) + 1));
        token = node_ptr->u8_1;
        GT_STORE_P(object2->ptr_0 , (LocalView_p2r9g_b15_00_003c25f4_ptr3 *) (((u8 *) node_ptr) + 2));
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        frame.slot_76 = (((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255);
        item_ptr = (void *) FUN_003c05c4();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) GT_LOAD_P(void, object3->voidptr_0))->ptr_0)->ptr_20)(GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_76);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
        break;

      case 9:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
        code_word = node_ptr->u8_0;
        GT_STORE_P(object2->ptr_0 , (LocalView_p2r9g_b15_00_003c25f4_ptr3 *) (((u8 *) node_ptr) + 1));
        token = node_ptr->u8_1;
        GT_STORE_P(object2->ptr_0 , (LocalView_p2r9g_b15_00_003c25f4_ptr3 *) (((u8 *) node_ptr) + 2));
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        frame.slot_78 = (((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255);
        item_ptr = (void *) FUN_003c044c();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) GT_LOAD_P(void, object3->voidptr_0))->ptr_0)->ptr_20)(GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_78);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
        break;

      case 10:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
        code_word = node_ptr->u8_0;
        GT_STORE_P(object2->ptr_0 , (LocalView_p2r9g_b15_00_003c25f4_ptr3 *) (((u8 *) node_ptr) + 1));
        token = node_ptr->u8_1;
        GT_STORE_P(object2->ptr_0 , (LocalView_p2r9g_b15_00_003c25f4_ptr3 *) (((u8 *) node_ptr) + 2));
        payload = node_ptr->u8_2;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 3);
        raw_value = node_ptr->u8_3;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 4);
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        frame.slot_68 = (((u32) ((u16) ((((u32) (((u32) raw_value) & 255)) << 8) | (((u32) payload) & 255)))) << 16) | ((u16) ((((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255)));
        item_ptr = (void *) FUN_003c02d4();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) ((void *) GT_LOAD_P(void, object3->voidptr_0)))->ptr_0)->ptr_20)((void *) GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_68);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
        break;

      case 0xb:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
        code_word = node_ptr->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 1));
        token = node_ptr->u8_1;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 2));
        payload = node_ptr->u8_2;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 3);
        raw_value = node_ptr->u8_3;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 4);
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        frame.slot_6c = (((u32) ((u16) ((((u32) (((u32) raw_value) & 255)) << 8) | (((u32) payload) & 255)))) << 16) | ((u16) ((((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255)));
        item_ptr = (void *) FUN_0039a8d4();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) ((void *) GT_LOAD_P(void, object3->voidptr_0)))->ptr_0)->ptr_20)((void *) GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_6c);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
        break;

      case 0xc:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
        code_word = node_ptr->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 1));
        token = node_ptr->u8_1;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 2));
        payload = node_ptr->u8_2;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 3);
        raw_value = node_ptr->u8_3;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 4);
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        frame.slot_70 = (((u32) ((u16) ((((u32) (((u32) raw_value) & 255)) << 8) | (((u32) payload) & 255)))) << 16) | ((u16) ((((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255)));
        item_ptr = (void *) FUN_00399db0();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) ((void *) GT_LOAD_P(void, object3->voidptr_0)))->ptr_0)->ptr_20)((void *) GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_70);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
        break;

      case 0xd:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
        code_word = node_ptr->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 1));
        token = node_ptr->u8_1;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 2));
        payload = node_ptr->u8_2;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 3);
        raw_value = node_ptr->u8_3;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 4);
        data_word = node_ptr->u8_4;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 5));
        field_value = node_ptr->u8_5;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 6));
        raw_word = node_ptr->u8_6;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 7));
        frame.slot_58 = (((u32) ((u16) ((((u32) (((u32) raw_value) & 255)) << 8) | (((u32) payload) & 255)))) << 16) | ((u16) ((((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255)));
        code_word = node_ptr->u8_7;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 8));
        frame.slot_54 = (((u32) ((u16) ((((u32) (((u32) code_word) & 255)) << 8) | (((u32) raw_word) & 255)))) << 16) | ((u16) ((((u32) (((u32) field_value) & 255)) << 8) | (((u32) data_word) & 255)));
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        item_ptr = (void *) FUN_003c015c();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) ((void *) GT_LOAD_P(void, object3->voidptr_0)))->ptr_0)->ptr_20)((void *) GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_58);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
        break;

      case 0xe:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
        code_word = node_ptr->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 1));
        token = node_ptr->u8_1;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 2));
        payload = node_ptr->u8_2;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 3);
        raw_value = node_ptr->u8_3;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 4);
        data_word = node_ptr->u8_4;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 5));
        field_value = node_ptr->u8_5;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 6));
        raw_word = node_ptr->u8_6;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 7));
        frame.slot_60 = (((u32) ((u16) ((((u32) (((u32) raw_value) & 255)) << 8) | (((u32) payload) & 255)))) << 16) | ((u16) ((((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255)));
        code_word = node_ptr->u8_7;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 8));
        frame.slot_5c = (((u32) ((u16) ((((u32) (((u32) code_word) & 255)) << 8) | (((u32) raw_word) & 255)))) << 16) | ((u16) ((((u32) (((u32) field_value) & 255)) << 8) | (((u32) data_word) & 255)));
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        item_ptr = (void *) FUN_003bffe4();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) ((void *) GT_LOAD_P(void, object3->voidptr_0)))->ptr_0)->ptr_20)((void *) GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_60);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
        break;

      case 0xf:
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
        code_word = node_ptr->u8_0;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 1));
        token = node_ptr->u8_1;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 2));
        payload = node_ptr->u8_2;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 3);
        raw_value = node_ptr->u8_3;
        GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 4);
        data_word = node_ptr->u8_4;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 5));
        field_value = node_ptr->u8_5;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 6));
        raw_word = node_ptr->u8_6;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 7));
        bits = node_ptr->u8_7;
        GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 8));
        frame.slot_74 = gt_fpu_bits(FUN_0036dec8((((u32) ((u16) ((((u32) (((u32) raw_value) & 255)) << 8) | (((u32) payload) & 255)))) << 16) | ((u16) ((((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255))), (((u32) ((u16) ((((u32) (((u32) bits) & 255)) << 8) | (((u32) raw_word) & 255)))) << 16) | ((u16) ((((u32) (((u32) field_value) & 255)) << 8) | (((u32) data_word) & 255)))));
        call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        item_ptr = (void *) FUN_00399db0();
        if (call_ptr == item_ptr)
      {
        GT_LOAD_FN(Vcall_003c25f4_1, GT_LOAD_P(Vtable_003c25f4_obj1, ((LocalView_p2r9g_b15_00_003c25f4_obj1 *) ((void *) GT_LOAD_P(void, object3->voidptr_0)))->ptr_0)->ptr_20)((void *) GT_LOAD_P(void, object3->voidptr_0), object3->s32_4, &frame.slot_74);
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }
      else
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) 1);
      }

    }

  }
  else
  {
    value4 = value4 + (-0x10000);
    if (value4 < 0)
    {
      return 0;
    }
    if ((((s32) ((u32) ((value->s32_c - value->s32_8) >> 2) * 0xcccccccdu))) <= value4)
    {
      return 0;
    }
    item_ptr = (void *) (GT_LOAD_P(void, value->voidptr_8) + (value4 * 0x14));
    if (item_ptr == 0)
    {
      return 0;
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr5, item_ptr->ptr_4);
    if (record_ptr != GT_LOAD_P(void, item_ptr->voidptr_8))
    {
      call_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_4);
      while (1)
      {
        if (call_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
        {
          call_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_c);
          if (call_ptr == 0)
          {
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c25f4_ptr3, object2->ptr_0);
            code_word = node_ptr->u8_0;
            GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 1));
            token = node_ptr->u8_1;
            GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) node_ptr) + 2));
            payload = node_ptr->u8_2;
            GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 3);
            raw_value = node_ptr->u8_3;
            GT_STORE_P(object2->ptr_0 , ((void *) node_ptr) + 4);
            call_ptr = (void *) ((__INTPTR_TYPE__) ((((u32) ((u16) ((((u32) (((u32) raw_value) & 255)) << 8) | (((u32) payload) & 255)))) << 16) | ((u16) ((((u32) (((u32) token) & 255)) << 8) | (((u32) code_word) & 255)))));
            if (object3->s32_0 != 0)
            {
              FUN_00315390(object3, record_ptr->u32_0, call_ptr);
            }
          }
          if (((s32) (((u32) ((__UINTPTR_TYPE__) call_ptr)))) < 1)
          {
            temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
          }
          else
          {
            cursor = 0;
            aux_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
            while (1)
            {
              FUN_00315590(frame.slot_44, object3, aux_ptr, cursor);
              cursor = cursor + 1;
              p2r9g_p2r9g_b15_00_003c25f4(value, object2, (void *) frame.slot_44, record_ptr->u32_8);
              FUN_00314a98(frame.slot_44);
              if (call_ptr == cursor)
                break;
              aux_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
            }

            temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
          }
        }
        else
        {
          FUN_ca7c_00315590(frame.slot_44, object3, record_ptr->u32_0, 0);
          p2r9g_p2r9g_b15_00_003c25f4(value, object2, (void *) frame.slot_44, record_ptr->u32_4);
          FUN_00314a98(frame.slot_44);
          temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
        }
        if (((void *) (((void *) record_ptr) + 0x10)) == temp_ptr)
          break;
        call_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_14);
        record_ptr = ((void *) record_ptr) + 0x10;
      }

      return 1;
    }
    label_1:
    aux_ptr = (void *) ((__INTPTR_TYPE__) 1);

  }
  return (u32) ((__UINTPTR_TYPE__) aux_ptr);
}
/* gt-local-literal: compiler-generated switch jump table */
