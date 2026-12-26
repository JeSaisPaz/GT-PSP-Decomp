/* GT PSP EBOOT 0x001c0efc - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001c0efc(Arg0Object_07b414 *value)
{
  LocalView_p2r9g_b07_00_001c0efc_tmp *object_ptr;
  u32 state;
  void *aux_ptr;
  LocalView_p2r9g_b07_00_001c0efc_tmp4 *item_ptr;
  u32 offset;
  s32 status;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c0efc_tmp4, value->ptr_44);
  item_ptr = 0;
  if (object_ptr != 0)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c0efc_tmp4, object_ptr->ptr_c);
    while (1)
    {
      if (item_ptr == 0)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c0efc_tmp, object_ptr->ptr_18);
      }
      else
      {
        do
        {
          p2r9g_p2r9g_b07_00_001c0efc((void *) item_ptr);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c0efc_tmp4, item_ptr->ptr_54);
        }
        while (item_ptr != 0);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c0efc_tmp, object_ptr->ptr_18);
      }
      if (object_ptr == 0)
        break;
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c0efc_tmp4, object_ptr->ptr_c);
    }

    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c0efc_tmp4, value->ptr_44);
  }
  object_ptr = (void *) value;
  while (1)
  {
    offset = 0;
    for (; item_ptr != 0; item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c0efc_tmp4, item_ptr->ptr_18))
    {
      offset = offset + item_ptr->s32_8;
    }

    state = FUN_00277f7c(object_ptr);
    item_ptr = (LocalView_p2r9g_b07_00_001c0efc_tmp4 *) ((__INTPTR_TYPE__) 1);
    if (offset < state)
      goto label_1;
    aux_ptr = (void *) FUN_001b6b0c(object_ptr);
    item_ptr = 0;
    if (aux_ptr == object_ptr)
      goto label_1;
    status = FUN_192f_001b6b0c(object_ptr);
    if (status == 0)
      break;
    object_ptr = (void *) ((__INTPTR_TYPE__) status);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001c0efc_tmp4, value->ptr_44);
  }

  item_ptr = 0;
  label_1:
  GT_STORE_P(value->voidptr_60 , (void *) ((__INTPTR_TYPE__) ((value->u32_60 & 0xfffffffb) | (((u32) ((__UINTPTR_TYPE__) item_ptr)) << 2))));

  return;
}
