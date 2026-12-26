/* GT PSP EBOOT 0x003cf718 - leaf helper */
#include "p2r7_b15_00.h"
void p2r7_p2r7_b15_00_003cf718(Arg0Object_fec05b *value)
{
  void *aux_ptr;
  s32 offset;
  LocalView_p2r7_b15_00_003cf718_ptr2 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r7_b15_00_003cf718_ptr2, value->ptr_2c);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  offset = ((s32) value->u32_34) >> 1;
  if ((value->u32_34 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_30);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, value->voidptr_28)) + offset))), GT_LOAD_P(void, value->voidptr_30));
  }
  ((FnPtr_003cf718_ptr_0) aux_ptr)(value->s32_28 + offset);
  if (value->u8_e == '\0')
  {
    FUN_002bc5f4(value);
    value->u32_8 = 0;
  }
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003cf718_1, GT_LOAD_P(Vtable_003cf718_ptr2, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003cf718_1, GT_LOAD_P(Vtable_003cf718_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
      return;
    }
  }
  return;
}
