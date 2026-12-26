/* GT PSP EBOOT 0x0032d600 - process the entry ring drained by 0x0032d77c. */
#include "gap_32d600.h"

void p2r9g_p2r9g_b12_00_0032d600(void *object, u32 value2)
{
  void *aux_ptr = ((void *) ((u8 *) object + 0x8fc));
  (void) value2;
  LocalView_p2r9g_b12_00_0032d77c_ptr *object_ptr;
  u32 cursor;
  s32 offset;

  cursor = 0;
  object_ptr = (void *) ((u8 *) object + 0x12b0);
  do
  {
    if ((object_ptr->s32_410 != 0) && ((offset = FUN_73c9_0032b704(object), offset == 0)))
    {
      u8 flag = 0;
      offset = FUN_0032c660(object, 0, object_ptr->u32_8, object_ptr->u32_c, ((void *) object_ptr) + 0x10, object_ptr->u32_410, object_ptr->u32_414, 0, 0, &flag);
      if (offset == 0)
      {
        FUN_003304e0(aux_ptr);
        offset = object_ptr->s32_418;
        if (flag == 0)
        {
          offset = offset + 1;
          object_ptr->s32_418 = offset;
        }
        if (9 < offset)
        {
          object_ptr->u32_8 = 0;
          object_ptr->u32_c = 0;
          FUN_00332018(((void *) object_ptr) + 0x10, 0, 0x400);
          object_ptr->u32_418 = 0;
          object_ptr->u32_410 = 0;
          object_ptr->u32_414 = 0;
        }
        FUN_0033057c(aux_ptr);
      }
      else
      {
        FUN_003304e0(aux_ptr);
        object_ptr->u32_8 = 0;
        object_ptr->u32_c = 0;
        FUN_00332018(((void *) object_ptr) + 0x10, 0, 0x400);
        object_ptr->u32_418 = 0;
        object_ptr->u32_410 = 0;
        object_ptr->u32_414 = 0;
        FUN_0033057c(aux_ptr);
      }
    }
    cursor = cursor + 1;
    object_ptr = (void *) (&object_ptr->s32_418);
  }
  while (cursor != 0x20);
}
