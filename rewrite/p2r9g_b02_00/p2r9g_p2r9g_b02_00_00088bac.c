/* GT PSP EBOOT 0x00088bac - leaf helper */
#include "p2r9g_b02_00.h"
void p2r9g_p2r9g_b02_00_00088bac(Arg0Object_494f4f *value, void *value2, u16 *object3, s32 value4)
{
  Frame_00088bac frame;
  u8 word;
  LocalView_p2r9g_b02_00_00088bac_tmp *object_ptr;
  LocalView_p2r9g_b02_00_00088bac_ptr *item_ptr;
  LocalView_p2r9g_b02_00_00088bac_tmp2 *node_ptr;
  LocalView_p2r9g_b02_00_00088bac_tmp3 *record_ptr;
  u32 result;
  LocalView_p2r9g_b02_00_00088bac_tmp5 *owner_ptr;
  u32 call_result;
  s32 offset;
  float value_f;
  u64 out_value;
  s32 state;
  LocalView_p2r9g_b02_00_NestedView_00088bac_2 *aux_ptr;
  s32 status;
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4);
  GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(void, record_ptr->voidptr_618));
  if (((*(u8 *) (void *) &GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00088bac_1, frame.slot_4c)->u32_0) == '\0') || ((offset = 0, value4 < 1)))
  {
    return;
  }
  do
  {
    call_result = (u32) (*object3);
    record_ptr = (void *) FUN_000d6788(record_ptr, call_result);
    state = FUN_000d90e4(GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4), call_result);
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4);
    if (state == 0)
    {
      state = FUN_000d8858(aux_ptr, call_result);
      if (state == 0)
      {
        frame.slot_6c = record_ptr->u32_140;
        frame.slot_68 = record_ptr->u32_14;
        frame.slot_70 = call_result;
        result = FUN_000ce6b4(GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_00088bac_1, frame.slot_4c), &frame.slot_70, record_ptr->u32_30);
        record_ptr->u32_38 = result;
        aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4);
        if ((value->s32_34 != 0) && (0 < record_ptr->s32_14))
        {
          item_ptr = (void *) FUN_000d8d28(aux_ptr, call_result);
          value_f = (float) GT_LOAD_FN(Vcall_00088bac_1, GT_LOAD_P(Vtable_00088bac_ptr, item_ptr->ptr_0)->ptr_1c)(item_ptr);
          object_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_2c);
          node_ptr = (LocalView_p2r9g_b02_00_00088bac_tmp2 *) (((u8 *) GT_LOAD_P(void, value->voidptr_34)) + (call_result * 0xa8));
          node_ptr->s8_d8b = (s8) ((__INTPTR_TYPE__) object_ptr);
          object_ptr = ((void *) object_ptr) + (-1);
          node_ptr->u8_d89 = 1;
          node_ptr->u8_d8a = 0;
          owner_ptr = (LocalView_p2r9g_b02_00_00088bac_tmp5 *) (((u8 *) (((void *) node_ptr) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 4))) + 0xd78);
          node_ptr->s16_d8c = (s16) record_ptr->u32_14;
          result = FUN_000cc9a8(record_ptr, object_ptr);
          owner_ptr->u32_28 = result;
          owner_ptr->s32_68 = (s32) ((s16) gt_fpu_trunc_w(GenMulF(value_f, 3.6f)));
          FUN_00086d94(value->u32_34, call_result, ((void *) node_ptr) + 0xd78);
          result = FUN_000d67f0(GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4), call_result);
          FUN_000cc580(value_f, result, record_ptr->u32_30);
          aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4);
        }
      }
      else
      {
        aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4);
      }
    }
    object_ptr = (void *) FUN_000d8eac(aux_ptr, call_result);
    node_ptr = (void *) FUN_000d0fc0(value2);
    if (((void *) object_ptr) == node_ptr)
    {
      state = FUN_000d8858(GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4), call_result);
      if (state == 0)
      {
        item_ptr = (void *) (&frame.slot_64);
        GenStoreLE(&frame.slot_64, 0, 4, (u64) 0);
        while (1)
        {
          item_ptr->s32_4 = 0;
          item_ptr = ((void *) item_ptr) + 8;
          if (((void *) item_ptr) == (&frame.slot_54))
            break;
          item_ptr->s32_0 = 0;
        }

        object_ptr = (void *) FUN_000d6788(GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4), call_result);
        if (0 < object_ptr->s32_14)
        {
          frame.slot_50 = *((u32 *) (((u8 *) (((void *) record_ptr) + (record_ptr->s32_30 * 4))) + 0xc0));
          state = FUN_000d22fc(value2);
          if (state == 0)
          {
            if (record_ptr->s32_38 == 0)
            {
              aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4);
            }
            else
            {
              frame.slot_64 = FUN_00088afc(value, call_result, 0, 0);
              if (0xffffffff < frame.slot_64)
              {
                frame.slot_64 = 0;
              }
              aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4);
            }
            state = FUN_000d61c8(aux_ptr, call_result);
            if (state == 1)
            {
              out_value = FUN_00088afc(value, call_result, 0, 1);
              goto label_1;
            }
            object_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
          }
          else
          {
            state = FUN_000db324(GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4), call_result, 0);
            if (state == 0x481907ff)
            {
              object_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
            }
            else
            {
              frame.slot_64 = (((u64) ((u32) GenLoadLE(&frame.slot_64, 4, 4))) << 32) | ((u32) ((*((s32 *) (((u8 *) (((void *) record_ptr) + (record_ptr->s32_30 * 4))) + 0xc0))) - (*((s32 *) (((record_ptr->s32_30 * 0xc) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4)->voidptr_618)) + 0x23c)))));
              out_value = frame.slot_5c;
              label_1:
              object_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);

              frame.slot_5c = out_value;
            }
          }
          word = 0;
          if (object_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
          {
            label_2:
            state = FUN_000d0db8(value2);

            if (state != 1)
              goto label_3;
            frame.slot_64 = 0;
            frame.slot_5c = 0;
          }
          else
          {
            state = FUN_00113898(value->u32_8);
            word = state == 0;
            if (value->s32_1c == 2)
              goto label_2;
            label_3:
            if (!word)
              goto label_4;

          }
          object_ptr = 0;
          while (1)
          {
            status = FUN_00113840(value->u32_8);
            if (((s32) ((u32) status)) <= ((s32) ((u32) ((__UINTPTR_TYPE__) object_ptr))))
              break;
            status = FUN_00114438(GT_LOAD_P(void, value->voidptr_8), call_result, object_ptr);
            if (status != 0)
            {
              FUN_0008724c(value, object_ptr, frame.slot_50, &frame.slot_64);
            }
            status = FUN_00114438(GT_LOAD_P(void, value->voidptr_8), *((u32 *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4)->voidptr_618) + (record_ptr->s32_2c * 0xc))), object_ptr);
            if (status == 0)
            {
              object_ptr = (LocalView_p2r9g_b02_00_00088bac_tmp *) (((u8 *) object_ptr) + 1);
            }
            else
            {
              if (((u32) GenLoadLE(&frame.slot_5c, 4, 4)) == 0)
              {
                FUN_1fde_0008724c(value, object_ptr, 0, &frame.slot_5c);
              }
              object_ptr = (LocalView_p2r9g_b02_00_00088bac_tmp *) (((u8 *) object_ptr) + 1);
            }
          }

        }
      }
    }
    label_4:
    offset = offset + 1;

    object3 = (u16 *) (((u8 *) object3) + 2);
    if (value4 == offset)
    {
      return;
    }
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00088bac_tmp3, value->ptr_4);
  }
  while (1);
}
