/* GT PSP EBOOT 0x0036f94c - leaf helper */
#include "p2r9s_b13_01.h"
u32 p2r9s_p2r9s_b13_01_0036f94c(Arg0Object_fb3976 *value, Arg1Object_7c297b *value2)
{
  Frame_0036f94c frame;
  u8 state;
  s8 status;
  LocalView_p2r9s_b13_01_0036f94c_ptr *object_ptr;
  s32 offset;
  void *aux_ptr;
  u8 *temp_ptr;
  u8 mode;
  LocalView_p2r9s_b13_01_0036f94c_ptr3 *item_ptr;
  u8 *cursor;
  s8 *call_ptr;
  s8 *scan_ptr;
  s32 *data_ptr;
  LocalView_p2r9s_b13_01_0036f94c_ptr8 *node_ptr;
  FUN_00332018(value2, 0, 0x9c8);
  value->u32_4e4 = 0;
  value->u32_4d4 = 0;
  if ((value->s32_4d0 == 0) || ((object_ptr = (void *) FUN_0037321c(value->s32_4d0 + (-1), ((void *) value) + 0x4d8), object_ptr == 0)))
  {
    return 5;
  }
  node_ptr = (void *) (((u8 *) object_ptr) + (((u8 *) ((__INTPTR_TYPE__) 4)) - ((u8 *) GT_LOAD_P(LocalView_p2r9s_b13_01_0036f94c_ptr8, object_ptr->ptr_4))));
  call_ptr = (void *) (((u8 *) node_ptr) + 9);
  value2->u32_9ac = value->u32_4e0;
  offset = FUN_00331f60(call_ptr);
  item_ptr = (LocalView_p2r9s_b13_01_0036f94c_ptr3 *) ((((u8 *) call_ptr) + offset) + 1);
  scan_ptr = call_ptr;
  if ((node_ptr->s8_9 == 'e') && (node_ptr->s8_a == 'h'))
  {
    scan_ptr = (void *) (((u8 *) node_ptr) + 0xb);
    aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    item_ptr = (LocalView_p2r9s_b13_01_0036f94c_ptr3 *) ((((u8 *) call_ptr) + offset) + 5);
    GT_STORE_P(value2->ptr_9c4 , (void *) aux_ptr);
  }
  aux_ptr = (void *) FUN_0036e7a4(item_ptr, ((void *) value2) + 0x9b8);
  temp_ptr = (void *) FUN_dbe8_0036e7d8(aux_ptr, ((void *) value2) + 0x9b4);
  if (((s8) node_ptr->s32_8) == '\x01')
  {
    cursor = temp_ptr + 1;
    value2->u32_9bc = (u32) (*temp_ptr);
    value2->u8_9c1 = 0xff;
    status = *scan_ptr;
  }
  else
  {
    cursor = (void *) FUN_5b91_0036e7a4(temp_ptr, &value2->u32_9bc);
    value2->u8_9c1 = 0xff;
    status = *scan_ptr;
  }
  temp_ptr = 0;
  if (status == 'z')
  {
    cursor = (void *) FUN_dbe8_0036e7a4(cursor, frame.slot_40);
    value2->u8_9c2 = 1;
    scan_ptr = (void *) (((u8 *) scan_ptr) + 1);
    status = *scan_ptr;
    temp_ptr = cursor + frame.slot_40[0];
  }
  while (status != '\0')
  {
    if (status == 'L')
    {
      state = *cursor;
      scan_ptr = (void *) (((u8 *) scan_ptr) + 1);
      cursor = cursor + 1;
      value2->u8_9c1 = state;
      status = *scan_ptr;
    }
    else
      if (status == 'R')
    {
      state = *cursor;
      scan_ptr = (void *) (((u8 *) scan_ptr) + 1);
      cursor = cursor + 1;
      value2->u8_9c0 = state;
      status = *scan_ptr;
    }
    else
    {
      if (status != 'P')
      {
        cursor = temp_ptr;
        goto label_1;
      }
      state = *cursor;
      scan_ptr = scan_ptr + 1;
      aux_ptr = (void *) FUN_0036e704(state, value);
      cursor = (void *) FUN_0036e830(state, aux_ptr, cursor + 1, ((void *) value2) + 0x9b0);
      status = *scan_ptr;
    }
  }

  if (temp_ptr == 0)
  {
    label_1:
    if (cursor == 0)
    {
      return 3;
    }

  }
  else
  {
    cursor = temp_ptr;
  }
  FUN_0036f410(cursor, (((s32) ((__INTPTR_TYPE__) node_ptr)) + GT_LOAD_P(void, node_ptr->voidptr_0)) + 4, value, value2);
  state = value2->u8_9c0;
  if (state == 0xff)
  {
    offset = 0;
  }
  else
  {
    mode = state & 7;
    if (mode != 2)
    {
      if (mode < 3)
      {
        if ((state & 7) != 0)
        {
          label_2:
          FUN_00373b04();

        }
      }
      else
        if (mode != 3)
      {
        offset = 0x10;
        if (mode != 4)
          goto label_2;
        goto label_3;
      }
      status = value2->s8_9c2;
      node_ptr = ((void *) object_ptr) + 0x10;
      goto label_4;
    }
    offset = 4;
  }
  label_3:
  status = value2->s8_9c2;

  node_ptr = (LocalView_p2r9s_b13_01_0036f94c_ptr8 *) ((((u8 *) object_ptr) + offset) + 8);
  label_4:
  data_ptr = 0;

  if (status != '\0')
  {
    node_ptr = (void *) FUN_0036e7a4(node_ptr, frame.slot_40);
    data_ptr = (s32 *) (((u8 *) node_ptr) + frame.slot_40[0]);
  }
  status = ((u8) value2->s8_9c1);
  if (status != (-1))
  {
    aux_ptr = (void *) FUN_0036e704(status, value);
    node_ptr = (void *) FUN_0036e830(status, aux_ptr, node_ptr, ((Arg0Object_fb3976 *) ((void *) value + 0x4d4)));
  }
  if (data_ptr != 0)
  {
    node_ptr = (void *) data_ptr;
  }
  FUN_0036f410(node_ptr, (((s32) ((__INTPTR_TYPE__) object_ptr)) + GT_LOAD_P(void, object_ptr->voidptr_0)) + 4, value, value2);
  return 0;
}
