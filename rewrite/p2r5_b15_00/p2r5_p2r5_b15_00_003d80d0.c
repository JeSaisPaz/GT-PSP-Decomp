/* GT PSP EBOOT 0x003d80d0 - leaf helper */
#include "p2r5_b15_00.h"
void p2r5_p2r5_b15_00_003d80d0(Arg0Object_88ef68 *value, void *value2)
{
  s32 offset;
  LocalView_p2r5_b15_00_003d80d0_ptr *object_ptr;
  if (value != value2)
  {
    do
    {
      object_ptr = GT_LOAD_P(LocalView_p2r5_b15_00_003d80d0_ptr, value->ptr_4);
      if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(Vcall_003d80d0_1, GT_LOAD_P(Vtable_003d80d0_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_003d80d0_1, GT_LOAD_P(Vtable_003d80d0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      value = ((void *) value) + 8;
    }
    while (value != value2);
  }
  return;
}
