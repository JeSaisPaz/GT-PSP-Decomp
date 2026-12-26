/* GT PSP EBOOT 0x002e4a1c - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002e4a1c(Arg0Object_578739 *value, Arg1Object_f5be85 *value2)
{
  Frame_002e4a1c frame;
  u8 state;
  u8 word;
  u16 data_word;
  s16 status;
  LocalView_p2r9s_b11_00_002e4a1c_tmp *object_ptr;
  void *aux_ptr;
  s8 mode;
  LocalView_p2r9s_b11_00_002e4a1c_tmp3 *item_ptr;
  LocalView_p2r9s_b11_00_002e4a1c_tmp4 *node_ptr;
  s32 offset;
  u8 *temp_ptr;
  void *call_ptr;
  s32 flag;
  void *work_ptr;
  s32 kind;
  s32 pitch;
  s32 base;
  offset = 0;
  data_word = value2->u16_2;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b11_00_002e4a1c_tmp3, value->ptr_10);
  work_ptr = (void *) ((__INTPTR_TYPE__) ((s32) value->s16_40));
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b11_00_002e4a1c_tmp4, item_ptr->ptr_10);
  if ((data_word & 0x10) != 0)
  {
    work_ptr = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) work_ptr)) * value2->s16_8) >> 0xc));
  }
  if (item_ptr->s32_14 == 1)
  {
    offset = (s32) value->s8_b;
    object_ptr = ((void *) item_ptr) + (offset * 6);
    work_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((((s32) ((((s32) (((s32) ((__INTPTR_TYPE__) work_ptr)) * ((u32) object_ptr->u8_3a))) >> 7) * ((u32) object_ptr->u8_3b))) >> 7) * ((u32) (*(((u8 *) (((void *) node_ptr) + offset)) + 0xd4))))) >> 7));
  }
  object_ptr = work_ptr;
  if ((data_word & 4) != 0)
  {
    object_ptr = (LocalView_p2r9s_b11_00_002e4a1c_tmp *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) work_ptr)) * value2->s16_4) >> 0xc));
  }
  if ((data_word & 8) != 0)
  {
    work_ptr = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) work_ptr)) * value2->s16_6) >> 0xc));
  }
  state = value->u8_50;
  object_ptr = (LocalView_p2r9s_b11_00_002e4a1c_tmp *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) object_ptr)) * value->s16_48) >> 0xc));
  work_ptr = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) work_ptr)) * value->s16_4a) >> 0xc));
  frame.slot_4c = (s32) ((__INTPTR_TYPE__) object_ptr);
  if (state == '\x01')
  {
    frame.slot_4c = (((s32) ((__INTPTR_TYPE__) object_ptr)) * ((s32) ((__INTPTR_TYPE__) object_ptr))) >> 0xc;
    if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
    {
      frame.slot_4c = -frame.slot_4c;
    }
  }
  frame.slot_48 = (s32) ((__INTPTR_TYPE__) work_ptr);
  if (state == '\x01')
  {
    frame.slot_48 = (((s32) ((__INTPTR_TYPE__) work_ptr)) * ((s32) ((__INTPTR_TYPE__) work_ptr))) >> 0xc;
    if (((s32) ((__UINTPTR_TYPE__) work_ptr)) < 0)
    {
      frame.slot_48 = -frame.slot_48;
    }
  }
  /* $s0: a signed offset that the EBOOT keeps in one register and later stores as a word */
  pitch = (s32) value->s16_42;
  if ((data_word & 0x20) != 0)
  {
    pitch = pitch + (*((s16 *) (((void *) value2) + 0xa)));
  }
  if (item_ptr->s32_14 == 1)
  {
    pitch = pitch + (((*(((u8 *) (((void *) item_ptr) + (offset * 6))) + 0x3c)) - 0x40) * 0x10);
  }
  word = node_ptr->u8_11;
  if ((word & 0xc) != 0)
  {
    base = (s32) gt_u32_from_ptr((void *) FUN_002e29a0(((void *) node_ptr) + 0x70, 5));
    pitch = pitch - base;
    if ((word & 4) != 0)
    {
      pitch = 0x2000 - pitch;
    }
    if ((word & 8) != 0)
    {
      pitch = 0;
    }
    pitch = pitch + base;
  }
  aux_ptr = gt_ptr_from_u32((u32) pitch);
  frame.slot_40 = 0x1000;
  if ((data_word & 0x1000) != 0)
  {
    frame.slot_40 = (s32) value2->s16_18;
  }
  mode = (s8) value->u8_36;
  frame.slot_2c = (s32) mode;
  frame.slot_30 = 0;
  kind = (s32) value->s16_44;
  flag = (s32) value->s16_46;
  if ((data_word & 0x40) != 0)
  {
    kind = (kind * value2->s16_c) >> 0xc;
  }
  if ((data_word & 0x80) != 0)
  {
    flag = (flag * value2->s16_e) >> 0xc;
  }
  frame.slot_3c = kind;
  if (state == '\x01')
  {
    frame.slot_3c = (kind * kind) >> 0xc;
    if (kind < 0)
    {
      frame.slot_3c = -frame.slot_3c;
    }
  }
  frame.slot_38 = flag;
  if (state == '\x01')
  {
    frame.slot_38 = (flag * flag) >> 0xc;
    if (flag < 0)
    {
      frame.slot_38 = -frame.slot_38;
    }
  }
  temp_ptr = 0;
  if ('\0' < mode)
  {
    status = value->s16_38;
    node_ptr = ((void *) value) + 0x30;
    frame.slot_50 = (u32) word;
    GT_STORE_P(frame.slot_44 , (void *) aux_ptr);
    while (1)
    {
      if ((-1) < status)
      {
        GT_STORE_P(frame.slot_34 , (void *) temp_ptr);
        FUN_6fa3_002eb874((s32) status, 4, &frame.slot_50, 0);
        mode = (s8) value->u8_36;
      }
      temp_ptr = ((void *) temp_ptr) + 1;
      if (((s32) mode) <= ((s32) (((u32) ((__UINTPTR_TYPE__) temp_ptr)))))
        break;
      status = node_ptr->s16_a;
      node_ptr = (LocalView_p2r9s_b11_00_002e4a1c_tmp4 *) (((u8 *) node_ptr) + 2);
    }

  }
  return;
}
