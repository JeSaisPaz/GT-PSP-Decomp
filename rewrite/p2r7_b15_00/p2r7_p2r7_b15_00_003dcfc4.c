/* GT PSP EBOOT 0x003dcfc4 - leaf helper */
#include "p2r7_b15_00.h"
u32 p2r7_p2r7_b15_00_003dcfc4(Arg0Object_c4f9ff *value, u32 value2)
{
  void *aux_ptr;
  s32 offset;
  u32 word;
  LocalView_p2r7_b15_00_003dcfc4_ptr2 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r7_b15_00_003dcfc4_ptr2, value->ptr_2c);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  value->u32_18 = value2;
  value->u8_e = 0;
  value->u32_1c = 0;
  offset = ((s32) value->u32_34) >> 1;
  if ((value->u32_34 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_30);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, value->voidptr_28)) + offset))), GT_LOAD_P(void, value->voidptr_30));
  }
  ((FnPtr_003dcfc4_ptr_0) aux_ptr)(value->s32_28 + offset);
  value->u32_18 = 0;
  word = value->u32_1c;
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003dcfc4_1, GT_LOAD_P(Vtable_003dcfc4_ptr2, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003dcfc4_1, GT_LOAD_P(Vtable_003dcfc4_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  return word;
}
