/* GT PSP EBOOT 0x003bbf84 - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_003bbf84(Arg0Object_a7715f *value)
{
  void *aux_ptr;
  s32 offset;
  LocalView_g2m_b14_003bbf84_ptr2 *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b14_003bbf84_ptr2, value->ptr_2c);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  offset = ((s32) value->u32_34) >> 1;
  if ((value->u32_34 & 1) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_30);
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, value->voidptr_28)) + offset))), GT_LOAD_P(void, value->voidptr_30)));
  }
  ((FnPtr_003bbf84_ptr_0) aux_ptr)(value->s32_28 + offset);
  if (value->u8_e == '\0')
  {
    FUN_002bc5f4(value);
    value->u32_8 = 0;
  }
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003bbf84_1, GT_LOAD_P(Vtable_003bbf84_ptr2, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003bbf84_1, GT_LOAD_P(Vtable_003bbf84_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
      return;
    }
  }
  return;
}
