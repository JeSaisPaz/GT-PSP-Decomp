/* GT PSP EBOOT 0x002d4094 - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002d4094(Arg0Object_abdaa8 *object)
{
  u8 state;
  u8 word;
  LocalView_p2r9s_b11_00_002d4094_tmp *object_ptr;
  s8 offset;
  s32 delta;
  LocalView_p2r9s_b11_00_002d4094_tmp3 *item_ptr;
  LocalView_p2r9s_b11_00_002d4094_ptr *node_ptr;
  s32 status;
  void *aux_ptr;
  status = object->s32_2c;
  if (status < 200)
  {
    status = 200;
  }
  if (0 < object->s32_28)
  {
    delta = 0;
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_24);
    object_ptr = 0;
    do
    {
      item_ptr = aux_ptr;
      word = item_ptr->s16_2 <= status;
      offset = (s8) delta;
      if (word && (status <= item_ptr->s16_4))
      {
        object->s8_9 = offset;
        object->u8_19 = 0xff;
        break;
      }
      if (((object_ptr != 0) && (object_ptr->s16_4 < status)) && (!word))
      {
        object->s8_9 = offset + (-1);
        object->u8_19 = offset;
        break;
      }
      delta = delta + 1;
      aux_ptr = ((void *) item_ptr) + 0x10;
      object_ptr = (void *) item_ptr;
    }
    while (object->s32_28 != delta);
  }
  offset = object->s8_9;
  state = object->u8_19;
  if (((s8) object->s32_18) == offset)
  {
    object->s8_9 = state;
  }
  else
  {
    if (((s8) state) != ((s8) object->s32_8))
      goto label_1;
    object->s8_9 = state;
  }
  object->u8_19 = offset;
  label_1:
  aux_ptr = 0;

  offset = object->s8_9;
  node_ptr = ((void *) object) + 4;
  while (1)
  {
    delta = (s32) offset;
    object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_4);
    node_ptr->s8_4 = offset;
    if (delta < 0)
    {
      if ((-1) < ((s8) ((__INTPTR_TYPE__) object_ptr)))
      {
        GT_LOAD_FN(Vcall_002d4094_1, GT_LOAD_P(Vtable_002d4094_object, object->ptr_0)->ptr_28)(object, aux_ptr, 0, 0);
      }
    }
    else
    {
      object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_002d4094_2, GT_LOAD_P(Vtable_002d4094_object, object->ptr_0)->ptr_18)(object, (s32) ((s8) ((__INTPTR_TYPE__) object_ptr)), delta));
      if (object_ptr == 0)
      {
        GT_LOAD_FN(Vcall_002d4094_1, GT_LOAD_P(Vtable_002d4094_object, object->ptr_0)->ptr_28)(object, aux_ptr, status, 1);
        FUN_002d400c(object, aux_ptr, status, 0);
        GT_LOAD_FN(Vcall_002d4094_3, GT_LOAD_P(Vtable_002d4094_object, object->ptr_0)->ptr_1c)(object, node_ptr, delta);
        GT_LOAD_FN(Vcall_002d4094_4, GT_LOAD_P(Vtable_002d4094_object, object->ptr_0)->ptr_24)(object, aux_ptr);
      }
      else
      {
        FUN_002d400c(object, aux_ptr, status, 1);
        GT_LOAD_FN(Vcall_002d4094_4, GT_LOAD_P(Vtable_002d4094_object, object->ptr_0)->ptr_20)(object, aux_ptr);
      }
    }
    aux_ptr = ((u8 *) aux_ptr) + 1;
    if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
      break;
    offset = node_ptr->s8_15;
    node_ptr = ((void *) node_ptr) + 0x10;
  }

  return;
}
