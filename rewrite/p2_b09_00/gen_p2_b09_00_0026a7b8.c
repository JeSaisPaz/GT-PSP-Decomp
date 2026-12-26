/* GT PSP EBOOT 0x0026a7b8 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_0026a7b8(u32 *object, Arg1Object_504053 *object2, s32 value3, Arg3Object_79c55b *object4)
{
  Frame_0026a7b8 frame;
  s32 offset;
  LocalView_p2_b09_00_0026a7b8_ptr *object_ptr;
  if (((void *) object) != object2)
  {
    FUN_00257ad8(object, object2->u32_0);
  }
  if (value3 != 1)
  {
    return;
  }
  object_ptr = GT_LOAD_P(void, object2->voidptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ac6b8);
    offset = 0;
  }
  else
  {
    (void) offset;
  }
  GT_LOAD_FN(Vcall_0026a7b8_1, GT_LOAD_P(Vtable_0026a7b8_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_34, object_ptr);
  object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026a7b8_ptr, object4->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ac6b8);
    offset = 0;
  }
  else
  {
    (void) offset;
  }
  GT_LOAD_FN(Vcall_0026a7b8_1, GT_LOAD_P(Vtable_0026a7b8_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_30, object_ptr);
  offset = FUN_004206e4(&frame.slot_34, GT_LOAD_P(u8, frame.slot_30[0]), 0xffffffff, *((u32 *) (GT_LOAD_P(u8, frame.slot_30[0]) + (-0xc))));
  if (offset != (-1))
  {
    fn_str_basic_string_basic_string_7570_0038996c(&frame.slot_3c, &frame.slot_34, 0, offset + 1);
    FUN_002692d4(&frame.slot_38, &frame.slot_3c);
    if (object != (&frame.slot_38))
    {
      FUN_00257ad8(object, frame.slot_38);
    }
    FUN_002579ec(&frame.slot_38);
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((offset = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), offset < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), frame.slot_3e);
    }
  }
  if (((GT_LOAD_P(u8, frame.slot_30[0]) + (-0xc)) != gen_arru8_00570fd0) && ((offset = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_30[0]) + (-4), 0xffffffff), offset < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_30[0]) + (-0xc), &frame.slot_3f);
  }
  if (((GT_LOAD_P(u8, frame.slot_34) + (-0xc)) != gen_arru8_00570fd0) && ((offset = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_34) + (-4), 0xffffffff), offset < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_34) + (-0xc), &frame.slot_40);
  }
  return;
}
