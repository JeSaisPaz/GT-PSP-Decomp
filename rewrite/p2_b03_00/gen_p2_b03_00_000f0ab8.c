/* GT PSP EBOOT 0x000f0ab8 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f0ab8(Arg0Object_cbd384 *value, u32 value2)
{
  LocalView_p2_b03_00_000f0ab8_tmp *object_ptr;
  LocalView_p2_b03_00_000f0ab8_tmp2 *item_ptr;
  s32 offset;
  offset = 0;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f0ab8_tmp, value->ptr_4);
  while (1)
  {
    item_ptr = ((void *) object_ptr) + (object_ptr->s32_404 * 4);
    if ((((object_ptr->s32_404 + 0x10U) < 0x101) && ((item_ptr->u32_4 = 0x10, (((void *) item_ptr) + 8) != 0))) && ((FUN_000f187c(((void *) item_ptr) + 8, gt_ptr_from_u32(value2), offset), 0.01f < item_ptr->f32_34)))
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f0ab8_tmp, value->ptr_4);
      object_ptr->u32_404 = object_ptr->s32_404 + ((u32) (*((u16 *) (((u8 *) (((void *) object_ptr) + (object_ptr->s32_404 * 4))) + 4))));
    }
    offset = offset + 1;
    if (offset == 4)
      break;
    object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f0ab8_tmp, value->ptr_4);
  }

  return;
}
