/* GT PSP EBOOT 0x001cc3dc - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001cc3dc(Arg0Object_17e849 *object)
{
  u8 *object_bytes = (u8 *) object;
  Frame_001cc3dc frame;
  u8 word;
  s32 offset;
  LocalView_b07_proj_r2_01_001cc3dc_ptr *object_ptr;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c5d60);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c5fb8);
  FUN_002579ec(((void *) object) + 0x188);
  FUN_002579ec(((void *) object) + 0x184);
  FUN_002579ec(((void *) object) + 0x180);
  FUN_002579ec(((void *) object) + 0x17c);
  if ((((void *) object) != ((u32 *) ((s32) 0xfffffea0))) && ((object_ptr = ((void *) object) + 0x16c, (((void *) object) + 0x160) != ((Arg0Object_17e849 *) (object_bytes + 376)))))
  {
    do
    {
      FUN_003fe614(object_ptr->s32_0, object_ptr->s32_4, frame.slot_2f);
      offset = object_ptr->s32_0;
      if (offset != 0)
      {
        thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)offset), ((object_ptr->s32_8 - offset) >> 2) << 2, 4);
      }
      word = ((void *) (object_bytes + 352)) != object_ptr;
      object_ptr = (LocalView_b07_proj_r2_01_001cc3dc_ptr *) (((u8 *) object_ptr) + (-12));
    }
    while (word);
  }
  FUN_002579ec((Arg0Object_17e849 *) (object_bytes + 340));
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_150)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((offset = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_150)) + (-4)), 0xffffffff), offset < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_30);
  }
  FUN_00191714(object);
  thunk_FUN_00331254(object, 0x1d0, 4);
}
