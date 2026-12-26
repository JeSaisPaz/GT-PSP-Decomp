/* GT PSP EBOOT 0x001262c0 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_001262c0(Arg0Object_0923f8 *object, Arg1Object_c07377 *object2)
{
  Frame_001262c0 frame;
  void *cursor;
  s32 offset;
  u32 delta;
  void *aux_ptr;
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  delta = object2->u32_0;
  cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) aux_ptr) - object->s32_0)))) >> 1));
  frame.slot_20[0] = 0;
  if (delta < ((u32) ((__UINTPTR_TYPE__) cursor)))
  {
    FUN_003d9ba0(object, (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (delta * 2)), aux_ptr);
    cursor = (void *) GT_LOAD_P(void, object2->voidptr_0);
  }
  else
  {
    fn_str_vector_m_fill_insert_fix75c3dc_003da864(object, aux_ptr, delta - ((s32) ((__INTPTR_TYPE__) cursor)), frame.slot_20);
    cursor = (void *) GT_LOAD_P(void, object2->voidptr_0);
  }
  if (cursor != 0)
  {
    cursor = 0;
    aux_ptr = 0;
    do
    {
      delta = object2->u32_4;
      offset = object->s32_0;
      cursor = cursor + 1;
      *(((u8 *) aux_ptr) + offset) = *(((u8 *) aux_ptr) + delta);
      (((u8 *) aux_ptr) + offset)[1] = (((u8 *) aux_ptr) + delta)[1];
      aux_ptr = ((u8 *) aux_ptr) + 2;
    }
    while (cursor < GT_LOAD_P(void, object2->voidptr_0));
  }
  return;
}
