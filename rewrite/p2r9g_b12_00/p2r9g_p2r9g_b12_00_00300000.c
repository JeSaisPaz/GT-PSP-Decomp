/* GT PSP EBOOT 0x00300000 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_00300000(Arg0Object_ee1b73 *object)
{
  s16 word;
  u16 state;
  s32 status;
  LocalView_p2r9g_b12_00_00300000_tmp2 *object_ptr;
  u16 value;
  LocalView_p2r9g_b12_00_00300000_tmp3 *item_ptr;
  LocalView_p2r9g_b12_00_00300000_ptr *node_ptr;
  LocalView_p2r9g_b12_00_00300000_tmp4 *record_ptr;
  s16 *aux_ptr;
  s16 *temp_ptr;
  s16 *call_ptr;
  s16 *data_ptr;
  float value_f;
  object_ptr = 0;
  if ((-1) < ((s16) object->s32_1c))
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b12_00_00300000_ptr, object->ptr_24)->voidptr_0) + (((s16) object->s32_1c) * 0xf0);
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00300000_ptr, object->ptr_24);
  for (; object_ptr != 0; object_ptr = (LocalView_p2r9g_b12_00_00300000_tmp2 *) (((u8 *) GT_LOAD_P(void, node_ptr->voidptr_0)) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 0xf0)))
  {
    if ((object_ptr->u16_e2 & 0x80) == 0)
    {
      FUN_002fcdf0(object_ptr, object);
      value = object_ptr->u16_e2;
      if ((value & 4) == 0)
      {
        label_1:
        object_ptr->u16_e2 = value & 0xbfff;

      }
      else
      {
        if ((value & 0x4000) != 0)
        {
          if (((s32) (((u32) (*((u16 *) ((((u8 *) GT_LOAD_P(void, object->voidptr_7c)) + (object_ptr->s16_ea * 6)) + 2)))) << 0x11)) < 0)
          {
            object_ptr = (LocalView_p2r9g_b12_00_00300000_tmp2 *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_e8));
            goto label_2;
          }
          goto label_1;
        }
        object_ptr->u16_e2 = value & 0xbfff;
      }
      object_ptr = (LocalView_p2r9g_b12_00_00300000_tmp2 *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_e8));
    }
    else
    {
      object_ptr = (LocalView_p2r9g_b12_00_00300000_tmp2 *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_e8));
    }
    label_2:
    if (((s32) ((__INTPTR_TYPE__) object_ptr)) < 0)
      break;

  }

  FUN_002fe0ec(object);
  FUN_002ff0a8(object, object->s32_c0);
  FUN_002fd51c(object);
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_30);
  data_ptr = (void *) GT_LOAD_P(void, object->voidptr_2c);
  if (call_ptr != GT_LOAD_P(void, object->voidptr_2c))
  {
    while (1)
    {
      record_ptr = (LocalView_p2r9g_b12_00_00300000_tmp4 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00300000_tmp3, object->ptr_0)) + ((*data_ptr) * 0xf0));
      object_ptr = (void *) FUN_002fe3c4(object, record_ptr);
      if (object_ptr == 0)
        break;
      value = record_ptr->u16_e2;
      if ((value & 4) == 0)
      {
        if ((value & 0x10) == 0)
        {
          status = FUN_002fa0c4(record_ptr, object, (s32) (*data_ptr));
          item_ptr = (void *) FUN_002fc770(record_ptr, object, (s32) (*data_ptr), (u8) object->u8_c4);
          value = record_ptr->u16_e2;
          if ((status == 0) && (item_ptr == 0))
          {
            record_ptr->u16_e6 = 0x7fff;
          }
          else
          {
            record_ptr->u16_e6 = 0;
          }
          status = object->s32_c0;
        }
        else
        {
          status = object->s32_c0;
        }
      }
      else
      {
        status = object->s32_c0;
      }
      temp_ptr = (s16 *) (((u8 *) data_ptr) + 2);
      value_f = *((float *) (((u8 *) (((void *) record_ptr) + (status * 4))) + 0xa4));
      if (call_ptr == temp_ptr)
      {
        state = value & 4;
      }
      else
      {
        item_ptr = (LocalView_p2r9g_b12_00_00300000_tmp3 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00300000_tmp3, object->ptr_0)) + ((*temp_ptr) * 0xf0));
        aux_ptr = temp_ptr;
        if (value_f < (*((float *) (((u8 *) (((void *) item_ptr) + (status * 4))) + 0x98))))
        {
          state = value & 4;
        }
        else
        {
          do
          {
            if ((((value & 0x20) == 0) || (record_ptr->s16_e0 != item_ptr->s16_e0)) && (((value & 4) == 0) || ((item_ptr->u16_e2 & 4) == 0)))
            {
              status = FUN_002f9540(record_ptr, item_ptr);
              if (status == 0)
              {
                value = record_ptr->u16_e2;
              }
              else
              {
                status = FUN_002fba70(object, record_ptr, (s32) (*data_ptr), item_ptr, (s32) (*aux_ptr));
                if (status == 0)
                {
                  value = record_ptr->u16_e2;
                }
                else
                {
                  word = item_ptr->s16_e6;
                  record_ptr->u16_e2 = record_ptr->u16_e2 & 0xfffb;
                  item_ptr->u16_e2 = item_ptr->u16_e2 & 0xfffb;
                  FUN_002f9524(record_ptr, (s32) word);
                  FUN_002f9524(item_ptr, (s32) record_ptr->s16_e6);
                  object_ptr = (void *) FUN_002fefd4(object, object_ptr, record_ptr, item_ptr);
                  if (object_ptr == 0)
                  {
                    return;
                  }
                  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00300000_ptr, record_ptr->ptr_dc);
                  if (node_ptr == 0)
                  {
                    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00300000_ptr, item_ptr->ptr_dc);
                  }
                  else
                  {
                    GT_LOAD_FN(Vcall_00300000_1, GT_LOAD_P(Vtable_00300000_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, (s32) (*aux_ptr));
                    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00300000_ptr, item_ptr->ptr_dc);
                  }
                  if (node_ptr == 0)
                  {
                    value = record_ptr->u16_e2;
                  }
                  else
                  {
                    GT_LOAD_FN(Vcall_00300000_1, GT_LOAD_P(Vtable_00300000_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, (s32) (*data_ptr));
                    value = record_ptr->u16_e2;
                  }
                }
              }
            }
            aux_ptr = (s16 *) (((u8 *) aux_ptr) + 2);
            if (call_ptr == aux_ptr)
            {
              state = value & 4;
              break;
            }
            item_ptr = (LocalView_p2r9g_b12_00_00300000_tmp3 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00300000_tmp3, object->ptr_0)) + ((*aux_ptr) * 0xf0));
            state = value & 4;
          }
          while ((*((float *) (((u8 *) (((void *) item_ptr) + (object->s32_c0 * 4))) + 0x98))) <= value_f);
        }
      }
      if (state == 0)
      {
        object_ptr->u16_2 = object_ptr->u16_2 & 0xbfff;
      }
      FUN_002fce90(record_ptr, object);
      record_ptr->u16_e4 = 0xffff;
      record_ptr->u32_d4 = 0;
      data_ptr = temp_ptr;
      if (call_ptr == temp_ptr)
      {
        return;
      }
    }

  }
  return;
}
