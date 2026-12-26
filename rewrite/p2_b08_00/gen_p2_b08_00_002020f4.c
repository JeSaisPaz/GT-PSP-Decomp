/* GT PSP EBOOT 0x002020f4 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002020f4(Arg0Object_d5d759 *value, s32 value2, Arg2Object_9d3597 *value3)
{
  s32 offset;
  LocalView_p2_b08_00_002020f4_tmp2 *object_ptr;
  void *aux_ptr;
  LocalView_p2_b08_00_002020f4_ptr *item_ptr;
  offset = value2 * 0x60;
  object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002020f4_tmp2, value->ptr_a8);
  aux_ptr = ((u8 *) (((void *) object_ptr) + offset)) + 0x40;
  item_ptr = (void *) (&value->ptr_a8);
  if (value3 != aux_ptr)
  {
    FUN_597e_001601c4(aux_ptr, value3);
    *((u32 *) (((u8 *) (((void *) object_ptr) + offset)) + 0x50)) = value3->u32_10;
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002020f4_tmp2, value->ptr_a8);
  }
  if ((*((s32 *) (((u8 *) (((void *) object_ptr) + offset)) + 8))) == 1)
  {
    if ((-1) < (value2 + (-1)))
    {
      object_ptr = ((void *) object_ptr) + ((value2 + (-1)) * 0x60);
      if (object_ptr->s32_8 != 0)
      {
        object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002020f4_tmp2, item_ptr->ptr_0);
        goto label_1;
      }
      if (((void *) value3) != (((void *) object_ptr) + 0x40))
      {
        FUN_001601c4((LocalView_p2_b08_00_002020f4_tmp2 *) (((u8 *) object_ptr) + 0x40), value3);
        object_ptr->u32_50 = value3->u32_10;
      }
    }
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002020f4_tmp2, item_ptr->ptr_0);
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002020f4_tmp2, item_ptr->ptr_0);
  }
  label_1:
  if (((((*((s32 *) ((((u8 *) object_ptr) + offset) + 8))) == 0) && ((value2 + 1) < (((s32) ((u32) ((GT_LOAD_P(u8, value->ptr_ac) - ((u8 *) object_ptr)) >> 5) * 0xaaaaaaabu))))) && ((object_ptr = (LocalView_p2_b08_00_002020f4_tmp2 *) (((u8 *) object_ptr) + ((value2 + 1) * 0x60)), object_ptr->s32_8 == 1))) && (((void *) value3) != ((LocalView_p2_b08_00_002020f4_tmp2 *) (((u8 *) object_ptr) + 0x40))))
  {
    FUN_001601c4((LocalView_p2_b08_00_002020f4_tmp2 *) (((u8 *) object_ptr) + 0x40), value3);
    object_ptr->u32_50 = value3->u32_10;
  }

  return;
}
