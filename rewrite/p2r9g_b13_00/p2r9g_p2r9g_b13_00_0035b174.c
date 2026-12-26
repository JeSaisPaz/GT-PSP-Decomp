/* GT PSP EBOOT 0x0035b174 - leaf helper */
#include "p2r9g_b13_00.h"
s32 p2r9g_p2r9g_b13_00_0035b174(Arg0Object_14597d *object)
{
  u8 word;
  LocalView_p2r9g_b13_00_0035b174_tmp *object_ptr;
  LocalView_p2r9g_b13_00_0035b174_tmp2 *item_ptr;
  if (object->s32_0 == 0)
  {
    if (object == GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b13_00_0035b174_tmp, object->ptr_4)->voidptr_4))
    {
      return object->s32_c;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b174_tmp, object->ptr_8);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b174_tmp, object->ptr_8);
  }
  if (object_ptr != 0)
  {
    for (item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b174_tmp2, object_ptr->ptr_c); item_ptr != 0; item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b174_tmp2, item_ptr->ptr_c))
    {
      object_ptr = (void *) item_ptr;
    }

    return (s32) ((__INTPTR_TYPE__) object_ptr);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b174_tmp, object->ptr_4);
  if (object != GT_LOAD_P(void, object_ptr->voidptr_8))
  {
    return (s32) ((__INTPTR_TYPE__) object_ptr);
  }
  do
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b174_tmp2, object_ptr->ptr_4);
    word = object_ptr == GT_LOAD_P(void, item_ptr->voidptr_8);
    object_ptr = (void *) item_ptr;
  }
  while (word);
  return (s32) ((__INTPTR_TYPE__) item_ptr);
}
