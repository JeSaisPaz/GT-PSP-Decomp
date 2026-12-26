/* GT PSP EBOOT 0x0035e198 - leaf helper */
#include "p2r7_b13_00.h"
s32 p2r7_p2r7_b13_00_0035e198(Arg0Object_31e67e *object)
{
  LocalView_p2r7_b13_00_0035e198_ptr *object_ptr;
  s32 offset;
  s32 *aux_ptr;
  s32 *temp_ptr;
  temp_ptr = ((void *) object) + (-48);
  object_ptr = FUN_0035e100();
  aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
  if ((object->s32_0 != 0x432b2b00) || (object->s32_4 != 0x474e5543))
  {
    if (aux_ptr != 0)
    {
      FUN_0036059c();
    }
    GT_STORE_P(object_ptr->ptr_0 , temp_ptr);
    return 0;
  }
  offset = ((u32 *) object)[-7];
  if (offset < 0)
  {
    offset = -offset;
  }
  ((u32 *) object)[-7] = offset + 1;
  object_ptr->u32_4 = object_ptr->u32_4 + (-1);
  if (aux_ptr != temp_ptr)
  {
    GT_STORE_P(((GT_PTR32(void) *) object)[-8], (void *) aux_ptr);
    GT_STORE_P(object_ptr->ptr_0 , temp_ptr);
  }
  return ((u32 *) object)[-2];
}
