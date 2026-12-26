/* GT PSP EBOOT 0x003f4bfc - leaf helper */
#include "p2r7_b15_01.h"
u32 p2r7_p2r7_b15_01_003f4bfc(Arg0Object_629ab1 *value, void *value2, u32 value3)
{
  void *aux_ptr;
  LocalView_p2r7_b15_01_003f4bfc_ptr2 *object_ptr;
  object_ptr = value2 + (((s32) value->u32_8) >> 1);
  if ((value->u32_8 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_4);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, object_ptr->voidptr_0), GT_LOAD_P(void, value->voidptr_4));
  }
  return ((FnPtr_003f4bfc_ptr_0) aux_ptr)(object_ptr, value3, value3);
}
