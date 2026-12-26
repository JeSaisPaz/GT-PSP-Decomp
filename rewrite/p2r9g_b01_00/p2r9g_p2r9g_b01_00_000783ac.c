/* GT PSP EBOOT 0x000783ac - leaf helper */
#include "p2r9g_b01_00.h"
void p2r9g_p2r9g_b01_00_000783ac(Arg0Object_17873e *object)
{
  u32 result;
  LocalView_p2r9g_b01_00_000783ac_ptr *object_ptr;
  s32 offset;
  LocalView_p2r9g_b01_00_000783ac_ptr2 *item_ptr;
  u32 *aux_ptr;
  if (0 < object->s16_364)
  {
    offset = 0;
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000783ac_ptr, object->ptr_0);
    item_ptr = (void *) object;
    while (1)
    {
      item_ptr = ((void *) item_ptr) + 0xc;
      offset = offset + 1;
      GT_LOAD_FN(Vcall_000783ac_1, GT_LOAD_P(Vtable_000783ac_ptr, object_ptr->ptr_0)->ptr_20)(object_ptr, item_ptr);
      if (object->s16_364 <= offset)
        break;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000783ac_ptr, object->ptr_0);
    }

  }
  object->u16_364 = 0;
  if (0 < object->s16_366)
  {
    offset = 0;
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000783ac_ptr, object->ptr_128);
    item_ptr = (void *) object;
    aux_ptr = ((void *) object) + 0x12c;
    while (1)
    {
      offset = offset + 1;
      result = GT_LOAD_FN(Vcall_000783ac_3, GT_LOAD_P(Vtable_000783ac_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr);
      GT_LOAD_FN(Vcall_000783ac_1, GT_LOAD_P(Vtable_000783ac_obj1, ((LocalView_p2r9g_b01_00_000783ac_obj1 *) GT_LOAD_P(void, item_ptr->voidptr_128))->ptr_0)->ptr_14)(GT_LOAD_P(void, item_ptr->voidptr_128), GT_LOAD_P(void, item_ptr->voidptr_124));
      GT_LOAD_FN(Vcall_000783ac_2, GT_LOAD_P(Vtable_000783ac_obj2, ((LocalView_p2r9g_b01_00_000783ac_obj2 *) GT_LOAD_P(LocalView_p2r9g_b01_00_000783ac_ptr, object->ptr_0))->ptr_0)->ptr_24)((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000783ac_ptr, object->ptr_0), item_ptr->u32_128, aux_ptr);
      GT_LOAD_FN(Vcall_000783ac_1, GT_LOAD_P(Vtable_000783ac_obj1, ((LocalView_p2r9g_b01_00_000783ac_obj1 *) GT_LOAD_P(void, item_ptr->voidptr_128))->ptr_0)->ptr_14)(GT_LOAD_P(void, item_ptr->voidptr_128), result);
      if (object->s16_366 <= offset)
        break;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000783ac_ptr, item_ptr->ptr_134);
      item_ptr = ((void *) item_ptr) + 0xc;
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 12);
    }

  }
  object->u16_366 = 0;
  return;
}
