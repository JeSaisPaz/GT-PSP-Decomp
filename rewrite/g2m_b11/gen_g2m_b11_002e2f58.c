/* GT PSP EBOOT 0x002e2f58 - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002e2f58(void *value, Arg1Object_6121bd *value2, s32 value3)
{
  LocalView_g2m_b11_002e2f58_tmp *object_ptr;
  s32 state;
  s32 handle;
  LocalView_g2m_b11_002e2f58_tmp2 *item_ptr;
  LocalView_g2m_b11_002e2f58_tmp3 *node_ptr;
  node_ptr = 0;
  state = (u8) value2->u8_36;
  if (0 < state)
  {
    item_ptr = ((void *) value2) + 0x30;
    do
    {
      handle = item_ptr->s16_8;
      node_ptr = ((void *) node_ptr) + 1;
      if (handle >= 0)
      {
        if ((value3 != 0) || (handle != ((s32) ((__UINTPTR_TYPE__) value))))
        {
          FUN_002eb874(handle, 3, 0, 0);
        }
        FUN_002eb1a8((s32) item_ptr->s16_8);
        item_ptr->u16_8 = 0xffff;
        state = (u8) value2->u8_36;
      }
      item_ptr = ((void *) item_ptr) + 2;
    }
    while (((s32) ((__UINTPTR_TYPE__) node_ptr)) < state);
  }
  item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b11_002e2f58_tmp2, value2->ptr_10)->voidptr_1c);
  node_ptr = 0;
  if ((-1) < item_ptr->s32_8)
  {
    node_ptr = (void *) item_ptr;
  }
  do
  {
    if (node_ptr == 0)
    {
      return;
    }
    if (((void *) node_ptr) == value2)
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b11_002e2f58_tmp3, node_ptr->ptr_4);
    }
    else
    {
      if (node_ptr->s32_8 == value2->s32_8)
      {
        state = (u8) node_ptr->s8_36;
        item_ptr = 0;
        if (0 < state)
        {
          object_ptr = ((void *) node_ptr) + 0x30;
          do
          {
            item_ptr = ((void *) item_ptr) + 1;
            if ((-1) < object_ptr->s16_8)
            {
              FUN_002eb874((s32) object_ptr->s16_8, 3, 0, 0);
              FUN_002eb1a8((s32) object_ptr->s16_8);
              object_ptr->u16_8 = 0xffff;
              state = (u8) node_ptr->s8_36;
            }
            object_ptr = ((void *) object_ptr) + 2;
          }
          while (((s32) ((__UINTPTR_TYPE__) item_ptr)) < state);
          node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b11_002e2f58_tmp3, node_ptr->ptr_4);
          goto label_1;
        }
      }
      node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b11_002e2f58_tmp3, node_ptr->ptr_4);
    }
    label_1:
    if (node_ptr->s32_8 < 0)
    {
      node_ptr = 0;
    }

  }
  while (1);
}
