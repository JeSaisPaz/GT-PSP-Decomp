/* GT PSP EBOOT 0x0036fd9c - leaf helper */
#include "p2r9g_b13_01.h"
s32 p2r9g_p2r9g_b13_01_0036fd9c(Arg0Object_3f64b9 *object, Arg1Object_3ae11a *object2)
{
  Frame_0036fd9c frame;
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b13_01_0036fd9c_ptr *object_ptr;
  LocalView_p2r9g_b13_01_0036fd9c_ptr *item_ptr;
  u8 *call_ptr;
  if (GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0036fd9c_1, object2->ptr_74) == 0)
  {
    if (gen_u8_0056ebd1 != '\x04')
      goto label_1;
    GT_STORE_P(object2->ptr_74 , (void *) frame.slot_30);
    frame.slot_30[0] = object2->s32_4cc;
  }
  call_ptr = (void *) gen_arru8_0056ebb4;
  object_ptr = (void *) object2;
  item_ptr = (void *) object;
  do
  {
    temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    if (((temp_ptr != 0) && (aux_ptr != 0)) && (aux_ptr != temp_ptr))
    {
      FUN_00375a88(aux_ptr, temp_ptr, *call_ptr);
    }
    call_ptr = call_ptr + 1;
    item_ptr = ((void *) item_ptr) + 4;
    object_ptr = ((void *) object_ptr) + 4;
  }
  while (call_ptr != gen_arru8_0056ebb4 + 0x132);
  if (object->s32_74 != 0)
  {
    return 0;
  }
  if (gen_u8_0056ebd1 == '\x04')
  {
    return (GT_LOAD_P(LocalView_p2r9g_b13_01_NestedView_0036fd9c_1, object2->ptr_74)->s32_0 - object->s32_4cc) + object2->s32_4e4;
  }
  label_1:
  FUN_00373b04();

}
