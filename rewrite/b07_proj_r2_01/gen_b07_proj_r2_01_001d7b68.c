/* GT PSP EBOOT 0x001d7b68 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d7b68(Arg0Object_3f4c3c *object)
{
  u8 *object_bytes = (u8 *) object;
  Frame_001d7b68 frame;
  u8 word;
  s32 state;
  u32 *aux_ptr;
  LocalView_b07_proj_r2_01_001d7b68_ptr2 *object_ptr;
  LocalView_b07_proj_r2_01_001d7b68_ptr2 *item_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b8738);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b8970);
  FUN_002579ec(((void *) object) + 0x13c);
  FUN_002579ec(((void *) object) + 0x138);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_134)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_134)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_2d);
  }
  item_ptr = ((void *) object) + 0x11c;
  if ((((void *) object) != ((u32 *) ((s32) 0xfffffee4))) && (((void *) item_ptr) != (&object->voidptr_134)))
  {
    object_ptr = ((void *) object) + 0x128;
    while (1)
    {
      FUN_00402684(object_ptr->s32_0, object_ptr->s32_4, &frame.slot_2e);
      if (object_ptr->s32_0 != 0)
      {
        FUN_5ca4_00331254(object_ptr->s32_0);
      }
      if (item_ptr == object_ptr)
        break;
      object_ptr = ((void *) object_ptr) + (-12);
    }

  }
  object_ptr = (LocalView_b07_proj_r2_01_001d7b68_ptr2 *) (object_bytes + 260);
  if ((object_ptr != 0) && (object_ptr != item_ptr))
  {
    item_ptr = (LocalView_b07_proj_r2_01_001d7b68_ptr2 *) (object_bytes + 272);
    do
    {
      FUN_003ecbf0(item_ptr->s32_0, item_ptr->s32_4, &frame.slot_2f);
      if (item_ptr->s32_0 != 0)
      {
        FUN_5ca4_00331254(item_ptr->s32_0);
      }
      word = object_ptr != item_ptr;
      item_ptr = (LocalView_b07_proj_r2_01_001d7b68_ptr2 *) (((u8 *) item_ptr) + (-12));
    }
    while (word);
  }
  if (((void *) object) != ((u32 *) 0xffffff14))
  {
    while (item_ptr = (LocalView_b07_proj_r2_01_001d7b68_ptr2 *) (((u8 *) object_ptr) + (-12)), ((void *) object_ptr) != ((Arg0Object_3f4c3c *) (object_bytes + 236)))
    {
      FUN_003ecbf0(item_ptr->s32_0, ((u32 *) object_ptr)[-2], &frame.slot_30);
      object_ptr = item_ptr;
      if (item_ptr->s32_0 != 0)
      {
        FUN_5ca4_00331254(item_ptr->s32_0);
      }
    }

  }
  FUN_00167c0c(object);
  thunk_FUN_00331254(object, 0x1c0, 4);
}
