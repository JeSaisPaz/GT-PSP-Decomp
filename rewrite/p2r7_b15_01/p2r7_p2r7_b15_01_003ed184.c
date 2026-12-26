/* GT PSP EBOOT 0x003ed184 - leaf helper */
#include "p2r7_b15_01.h"
void p2r7_p2r7_b15_01_003ed184(Arg0Object_a8dcaf *value, u32 value2, Arg2Object_9eba0d *object3, u32 value4, Arg4Object_7d8d72 *object5)
{
  u32 result;
  void *cursor;
  s32 offset;
  void *aux_ptr;
  LocalView_p2r7_b15_01_003ed184_ptr2 *object_ptr;
  (void) value2;
  (void) value4;
  object_ptr = GT_LOAD_P(LocalView_p2r7_b15_01_003ed184_ptr2, object5->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a02e0);
  }
  result = GT_LOAD_FN(Vcall_003ed184_1, GT_LOAD_P(Vtable_003ed184_ptr2, object_ptr->ptr_0)->ptr_fc)(object_ptr);
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + (((s32) value->u32_18) >> 1)))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_003ed184_ptr_0) aux_ptr)(((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + (((s32) value->u32_18) >> 1));
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  ((FnPtr_003ed184_ptr_1) aux_ptr)(cursor + offset, result);
  return;
}
