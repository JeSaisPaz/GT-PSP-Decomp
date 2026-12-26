/* GT PSP EBOOT 0x0028af38 - leaf helper */
#include "p2r9g_b10_00.h"
void *p2r9g_p2r9g_b10_00_0028af38(Arg0Object_223cfb *value, Arg1Object_a8dd4c *object2, s8 value3)
{
  Frame_0028af38 frame;
  u8 word;
  LocalView_p2r9g_b10_00_0028af38_tmp *object_ptr;
  u32 *aux_ptr;
  LocalView_p2r9g_b10_00_0028af38_tmp2 *item_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b10_00_0028af38_tmp4 *node_ptr;
  LocalView_p2r9g_b10_00_0028af38_tmp5 *record_ptr;
  u32 data_word;
  void *call_ptr;
  void *cursor;
  u32 result;
  LocalView_p2r9g_b10_00_0028af38_tmp10 *owner_ptr;
  u64 call_result;
  void *data_ptr;
  u8 *value_bytes = (u8 *) value;
  FUN_00271a14(frame.slot_174, object2);
  object_ptr = (LocalView_p2r9g_b10_00_0028af38_tmp *) ((__INTPTR_TYPE__) ((value->s32_48 - value->s32_44) >> 2));
  data_ptr = ((void *) object_ptr) + (-1);
  if (((s32) ((__UINTPTR_TYPE__) data_ptr)) < 0)
  {
    object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
  }
  else
  {
    cursor = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) data_ptr)) * 4));
    word = 0;
    aux_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, value->voidptr_44))) + cursor;
    record_ptr = 0;
    do
    {
      item_ptr = (void *) FUN_00426fbc(*aux_ptr, frame.slot_174);
      node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, value->voidptr_44))) + cursor)));
      call_ptr = ((void *) record_ptr) + 1;
      cursor = cursor + (-4);
      if (item_ptr != (((void *) node_ptr) + 4))
      {
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) (-0x14))))
        {
          object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
          goto label_1;
        }
        if (((u32) ((object2->s32_4 - object2->s32_0) >> 2)) < 2)
        {
          if (word)
          {
            if (item_ptr->s32_18 == 3)
            {
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp10, value->ptr_30);
              if (value3 == '\0')
              {
                owner_ptr = (void *) object_ptr;
                if (object_ptr == 0)
                {
                  FUN_00257b7c(gen_str_004adcc0);
                  owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp10, value->ptr_30);
                }
                temp_ptr = (void *) ((__INTPTR_TYPE__) (~(((s32) ((u32) ((object_ptr->s32_28 - object_ptr->s32_24) >> 2) * 0xaaaaaaabu)))));
                if (owner_ptr == 0)
                {
                  FUN_00257b7c(gen_str_004adcc0);
                }
                FUN_00272aa0(frame.slot_17c);
                FUN_0026572c(frame.slot_128, frame.slot_174);
                frame.slot_124 = (u32) ((__UINTPTR_TYPE__) temp_ptr);
                thunk_FUN_1a9a_00257a78(frame.slot_120, frame.slot_17c);
                object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp5, owner_ptr->ptr_28);
                if (object_ptr == GT_LOAD_P(void, owner_ptr->voidptr_2c))
                {
                  fn_str_vector_m_insert_aux_004277f0(((void *) owner_ptr) + 0x24, GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp5, owner_ptr->ptr_28), frame.slot_128);
                }
                else
                {
                  record_ptr = 0;
                  if (object_ptr != 0)
                  {
                    FUN_0026572c(object_ptr, frame.slot_128);
                    object_ptr->u32_4 = frame.slot_124;
                    thunk_FUN_1a9a_00257a78(((void *) object_ptr) + 8, frame.slot_120);
                    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp5, owner_ptr->ptr_28);
                  }
                  GT_STORE_P(owner_ptr->ptr_28 , (void *) (((void *) record_ptr) + 0xc));
                }
                FUN_002579ec(frame.slot_120);
                FUN_1eba_00265d68(frame.slot_128);
                FUN_002579ec(frame.slot_17c);
                frame.slot_10c = 3;
                data_word = value->u32_78;
                GT_STORE_P(frame.slot_110 , (void *) temp_ptr);
                FUN_00384f44(&frame.slot_108, (Arg0Object_223cfb *) (value_bytes + 0x74));
                result = value->u32_50;
                frame.slot_104 = data_word;
                FUN_00427b2c(frame.slot_9c, frame.slot_174, &frame.slot_110);
                call_result = FUN_00427c8c(result, frame.slot_9c);
                frame.slot_148 = (u32) call_result;
                GenStoreLE(&frame.slot_3c, 0, 1, (u64) ((u8) (((u64) call_result) >> 0x20)));
                frame.slot_144 = (u8) frame.slot_3c;
                frame.slot_40 = frame.slot_148;
                if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_90), gen_arru8_00570fd0))
                {
                  FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_90) + (-0xc))), &frame.slot_185);
                  call_result = (((u64) frame.slot_3c) << 32) | ((u32) frame.slot_148);
                }
                frame.slot_3c = (u32) (((u64) call_result) >> 0x20);
                frame.slot_148 = (u32) call_result;
                FUN_1eba_00265d68(frame.slot_9c);
                if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108), gen_arru8_00570fd0))
                {
                  FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108) + (-0xc))), &frame.slot_186);
                }
              }
              else
              {
                owner_ptr = (void *) object_ptr;
                if (object_ptr == 0)
                {
                  FUN_00257b7c(gen_str_004adcc0);
                  owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp10, value->ptr_30);
                }
                temp_ptr = (void *) ((__INTPTR_TYPE__) (~(((s32) ((u32) ((object_ptr->s32_28 - object_ptr->s32_24) >> 2) * 0xaaaaaaabu)))));
                if (owner_ptr == 0)
                {
                  FUN_00257b7c(gen_str_004adcc0);
                }
                FUN_00272aa0(frame.slot_178);
                FUN_0026572c(frame.slot_11c, frame.slot_174);
                frame.slot_118 = (u32) ((__UINTPTR_TYPE__) temp_ptr);
                thunk_FUN_1a9a_00257a78(frame.slot_114, frame.slot_178);
                object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp5, owner_ptr->ptr_28);
                if (object_ptr == GT_LOAD_P(void, owner_ptr->voidptr_2c))
                {
                  fn_str_vector_m_insert_aux_004277f0((LocalView_p2r9g_b10_00_0028af38_tmp10 *) (((u8 *) owner_ptr) + 0x24), GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp5, owner_ptr->ptr_28), frame.slot_11c);
                }
                else
                {
                  record_ptr = 0;
                  if (object_ptr != 0)
                  {
                    FUN_0026572c(object_ptr, frame.slot_11c);
                    object_ptr->u32_4 = frame.slot_118;
                    thunk_FUN_1a9a_00257a78((LocalView_p2r9g_b10_00_0028af38_tmp *) (((u8 *) object_ptr) + 8), frame.slot_114);
                    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp5, owner_ptr->ptr_28);
                  }
                  GT_STORE_P(owner_ptr->ptr_28 , (LocalView_p2r9g_b10_00_0028af38_tmp5 *) (((u8 *) record_ptr) + 0xc));
                }
                FUN_002579ec(frame.slot_114);
                FUN_1eba_00265d68(frame.slot_11c);
                FUN_002579ec(frame.slot_178);
                frame.slot_10c = 3;
                data_word = value->u32_78;
                GT_STORE_P(frame.slot_110 , (void *) temp_ptr);
                FUN_00384f44(&frame.slot_108, (Arg0Object_223cfb *) (value_bytes + 0x74));
                result = value->u32_50;
                frame.slot_104 = data_word;
                FUN_00427b2c(frame.slot_88, frame.slot_174, &frame.slot_110);
                call_result = FUN_00427c8c(result, frame.slot_88);
                frame.slot_140 = (u32) call_result;
                GenStoreLE(&frame.slot_3c, 0, 1, (u64) ((u8) (((u64) call_result) >> 0x20)));
                frame.slot_13c = (u8) frame.slot_3c;
                frame.slot_40 = frame.slot_140;
                if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_7c), gen_arru8_00570fd0))
                {
                  FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_7c) + (-0xc))), &frame.slot_183);
                  call_result = (((u64) frame.slot_3c) << 32) | ((u32) frame.slot_140);
                }
                frame.slot_3c = (u32) (((u64) call_result) >> 0x20);
                frame.slot_140 = (u32) call_result;
                FUN_1eba_00265d68(frame.slot_88);
                if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108), gen_arru8_00570fd0))
                {
                  FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108) + (-0xc))), &frame.slot_184);
                }
              }
            }
            else
            {
              FUN_00271ed8(object2);
              temp_ptr = (void *) FUN_00288384(value);
              frame.slot_10c = item_ptr->s32_18;
              data_word = value->u32_78;
              GT_STORE_P(frame.slot_110 , (void *) temp_ptr);
              FUN_00384f44(&frame.slot_108, (Arg0Object_223cfb *) (value_bytes + 0x74));
              result = GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028af38_1, value->ptr_58)->u32_8;
              frame.slot_104 = data_word;
              FUN_00427b2c(frame.slot_b0, frame.slot_174, &frame.slot_110);
              call_result = FUN_00427c8c(result, frame.slot_b0);
              frame.slot_150 = (u32) call_result;
              GenStoreLE(&frame.slot_3c, 0, 1, (u64) ((u8) (((u64) call_result) >> 0x20)));
              frame.slot_14c = (u8) frame.slot_3c;
              frame.slot_40 = frame.slot_150;
              if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_a4), gen_arru8_00570fd0))
              {
                FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_a4) + (-0xc))), &frame.slot_187);
                call_result = (((u64) frame.slot_3c) << 32) | ((u32) frame.slot_150);
              }
              frame.slot_3c = (u32) (((u64) call_result) >> 0x20);
              frame.slot_150 = (u32) call_result;
              FUN_1eba_00265d68(frame.slot_b0);
              if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108), gen_arru8_00570fd0))
              {
                FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108) + (-0xc))), &frame.slot_188);
              }
            }
          }
          else
            if (item_ptr->s32_18 == 3)
          {
            temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_14);
          }
          else
          {
            FUN_00271ed8(object2);
            temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_14);
          }
        }
        else
          if (word)
        {
          if (item_ptr->s32_18 == 3)
          {
            if (value3 == '\0')
            {
              temp_ptr = (void *) FUN_00288384(value);
              data_word = value->u32_78;
              frame.slot_10c = 8;
              GT_STORE_P(frame.slot_110 , (void *) temp_ptr);
              FUN_00384f44(&frame.slot_108, (Arg0Object_223cfb *) (value_bytes + 0x74));
              result = GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028af38_1, value->ptr_58)->u32_8;
              frame.slot_104 = data_word;
              FUN_00427b2c(frame.slot_d8, frame.slot_174, &frame.slot_110);
              call_result = FUN_00427c8c(result, frame.slot_d8);
              frame.slot_160 = (u32) call_result;
              GenStoreLE(&frame.slot_3c, 0, 1, (u64) ((u8) (((u64) call_result) >> 0x20)));
              frame.slot_15c = (u8) frame.slot_3c;
              frame.slot_40 = frame.slot_160;
              if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_cc), gen_arru8_00570fd0))
              {
                FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_cc) + (-0xc))), &frame.slot_18b);
                call_result = (((u64) frame.slot_3c) << 32) | ((u32) frame.slot_160);
              }
              frame.slot_3c = (u32) (((u64) call_result) >> 0x20);
              frame.slot_160 = (u32) call_result;
              FUN_1eba_00265d68(frame.slot_d8);
              if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108), gen_arru8_00570fd0))
              {
                FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108) + (-0xc))), &frame.slot_18c);
              }
            }
            else
            {
              temp_ptr = (void *) FUN_00288384(value);
              data_word = value->u32_78;
              frame.slot_10c = 8;
              GT_STORE_P(frame.slot_110 , (void *) temp_ptr);
              FUN_00384f44(&frame.slot_108, (Arg0Object_223cfb *) (value_bytes + 0x74));
              result = GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028af38_1, value->ptr_58)->u32_8;
              frame.slot_104 = data_word;
              FUN_00427b2c(frame.slot_c4, frame.slot_174, &frame.slot_110);
              call_result = FUN_00427c8c(result, frame.slot_c4);
              frame.slot_158 = (u32) call_result;
              GenStoreLE(&frame.slot_3c, 0, 1, (u64) ((u8) (((u64) call_result) >> 0x20)));
              frame.slot_154 = (u8) frame.slot_3c;
              frame.slot_40 = frame.slot_158;
              if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_b8), gen_arru8_00570fd0))
              {
                FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_b8) + (-0xc))), &frame.slot_189);
                call_result = (((u64) frame.slot_3c) << 32) | ((u32) frame.slot_158);
              }
              frame.slot_3c = (u32) (((u64) call_result) >> 0x20);
              frame.slot_158 = (u32) call_result;
              FUN_1eba_00265d68(frame.slot_c4);
              if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108), gen_arru8_00570fd0))
              {
                FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108) + (-0xc))), &frame.slot_18a);
              }
            }
          }
          else
            if (value3 == '\0')
          {
            temp_ptr = (void *) FUN_00288384(value);
            data_word = value->u32_78;
            frame.slot_10c = 8;
            GT_STORE_P(frame.slot_110 , (void *) temp_ptr);
            FUN_00384f44(&frame.slot_108, (Arg0Object_223cfb *) (value_bytes + 0x74));
            result = GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028af38_1, value->ptr_58)->u32_8;
            frame.slot_104 = data_word;
            FUN_00427b2c(frame.slot_100, frame.slot_174, &frame.slot_110);
            call_result = FUN_00427c8c(result, frame.slot_100);
            frame.slot_170 = (u32) call_result;
            GenStoreLE(&frame.slot_3c, 0, 1, (u64) ((u8) (((u64) call_result) >> 0x20)));
            frame.slot_16c = (u8) frame.slot_3c;
            frame.slot_40 = frame.slot_170;
            if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_f4), gen_arru8_00570fd0))
            {
              FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_f4) + (-0xc))), &frame.slot_18f);
              call_result = (((u64) frame.slot_3c) << 32) | ((u32) frame.slot_170);
            }
            frame.slot_3c = (u32) (((u64) call_result) >> 0x20);
            frame.slot_170 = (u32) call_result;
            FUN_1eba_00265d68(frame.slot_100);
            if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108), gen_arru8_00570fd0))
            {
              FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108) + (-0xc))), &frame.slot_190);
            }
          }
          else
          {
            temp_ptr = (void *) FUN_00288384(value);
            data_word = value->u32_78;
            frame.slot_10c = 8;
            GT_STORE_P(frame.slot_110 , (void *) temp_ptr);
            FUN_00384f44(&frame.slot_108, (Arg0Object_223cfb *) (value_bytes + 0x74));
            result = GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028af38_1, value->ptr_58)->u32_8;
            frame.slot_104 = data_word;
            FUN_00427b2c(frame.slot_ec, frame.slot_174, &frame.slot_110);
            call_result = FUN_00427c8c(result, frame.slot_ec);
            frame.slot_168 = (u32) call_result;
            GenStoreLE(&frame.slot_3c, 0, 1, (u64) ((u8) (((u64) call_result) >> 0x20)));
            frame.slot_164 = (u8) frame.slot_3c;
            frame.slot_40 = frame.slot_168;
            if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_e0), gen_arru8_00570fd0))
            {
              FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_e0) + (-0xc))), &frame.slot_18d);
              call_result = (((u64) frame.slot_3c) << 32) | ((u32) frame.slot_168);
            }
            frame.slot_3c = (u32) (((u64) call_result) >> 0x20);
            frame.slot_168 = (u32) call_result;
            FUN_1eba_00265d68(frame.slot_ec);
            if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108), gen_arru8_00570fd0))
            {
              FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108) + (-0xc))), &frame.slot_18e);
            }
          }
        }
        else
        {
          temp_ptr = 0;
          if (item_ptr->s32_18 != 3)
          {
            temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_14);
          }
        }
        goto label_2;
      }
      if (((u8) node_ptr->s8_21) != '\0')
      {
        word = ((void *) data_ptr) != record_ptr;
      }
      aux_ptr = (u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) cursor) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, value->voidptr_44)))));
      record_ptr = call_ptr;
    }
    while (call_ptr != object_ptr);
    object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
  }
  label_1:
  owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);

  if (((u32) ((((u8 *) object_ptr) - ((u8 *) owner_ptr)) >> 2)) < 2)
  {
    if (value3 == '\0')
    {
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp5, value->ptr_70);
    }
    else
    {
      FUN_00271ed8(object2);
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
      owner_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp5, value->ptr_70);
    }
  }
  else
  {
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp5, value->ptr_70);
  }
  cursor = (void *) ((__INTPTR_TYPE__) 3);
  word = 1 < ((u32) ((((u8 *) object_ptr) - ((u8 *) owner_ptr)) >> 2));
  if (word)
  {
    cursor = (void *) ((__INTPTR_TYPE__) 8);
  }
  if ((((u8) record_ptr->s8_8) != '\0') && word)
  {
    fn_str_mdeclvalue_bfbb_00288e2c(&frame.slot_110, value, object2);
    if (GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028af38_2, frame.slot_110) != 0)
    {
      cursor = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028af38_2, frame.slot_110)->voidptr_14);
    }
    FUN_002579ec(&frame.slot_110);
  }
  frame.slot_10c = (s32) ((__INTPTR_TYPE__) cursor);
  if (cursor == ((void *) ((__INTPTR_TYPE__) 3)))
  {
    temp_ptr = (void *) FUN_00288424(value);
    data_word = value->u32_78;
    GT_STORE_P(frame.slot_110 , (void *) temp_ptr);
    FUN_00384f44(&frame.slot_108, ((Arg0Object_223cfb *) ((void *) value + 0x74)));
    result = value->u32_50;
    frame.slot_104 = data_word;
    FUN_00427b2c(frame.slot_60, frame.slot_174, &frame.slot_110);
    call_result = FUN_00427c8c(result, frame.slot_60);
    frame.slot_130 = (u32) call_result;
    GenStoreLE(&frame.slot_3c, 0, 1, (u64) ((u8) (((u64) call_result) >> 0x20)));
    frame.slot_12c = (u8) frame.slot_3c;
    frame.slot_40 = frame.slot_130;
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_54), gen_arru8_00570fd0))
    {
      FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_54) + (-0xc))), frame.slot_17f);
      call_result = (((u64) frame.slot_3c) << 32) | ((u32) frame.slot_130);
    }
    frame.slot_3c = (u32) (((u64) call_result) >> 0x20);
    frame.slot_130 = (u32) call_result;
    FUN_1eba_00265d68(frame.slot_60);
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108), gen_arru8_00570fd0))
    {
      FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108) + (-0xc))), &frame.slot_180);
    }
  }
  else
  {
    temp_ptr = (void *) FUN_00288384(value);
    data_word = value->u32_78;
    GT_STORE_P(frame.slot_110 , (void *) temp_ptr);
    FUN_00384f44(&frame.slot_108, ((Arg0Object_223cfb *) ((void *) value + 0x74)));
    result = GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028af38_1, value->ptr_58)->u32_8;
    frame.slot_104 = data_word;
    FUN_00427b2c(frame.slot_74, frame.slot_174, &frame.slot_110);
    call_result = FUN_00427c8c(result, frame.slot_74);
    frame.slot_138 = (u32) call_result;
    GenStoreLE(&frame.slot_3c, 0, 1, (u64) ((u8) (((u64) call_result) >> 0x20)));
    frame.slot_134 = (u8) frame.slot_3c;
    frame.slot_40 = frame.slot_138;
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_68), gen_arru8_00570fd0))
    {
      FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_68) + (-0xc))), &frame.slot_181);
      call_result = (((u64) frame.slot_3c) << 32) | ((u32) frame.slot_138);
    }
    frame.slot_3c = (u32) (((u64) call_result) >> 0x20);
    frame.slot_138 = (u32) call_result;
    FUN_1eba_00265d68(frame.slot_74);
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108), gen_arru8_00570fd0))
    {
      FUN_0038142c(((LocalView_p2r9g_b10_00_0028af38_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028af38_tmp, frame.slot_108) + (-0xc))), &frame.slot_182);
    }
  }
  label_2:
  FUN_73c9_00265d68(frame.slot_174);

  return temp_ptr;
}
