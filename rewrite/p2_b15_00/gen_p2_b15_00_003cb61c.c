/* GT PSP EBOOT 0x003cb61c - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003cb61c(Arg0Object_843417 *value)
{
  Frame_003cb61c frame;
  u8 result;
  u32 call_result;
  LocalView_p2_b15_00_003cb61c_ptr *object_ptr;
  void *aux_ptr;
  if (value->s32_538 != 0)
  {
    aux_ptr = ((void *) value) + 0x78;
    frame.slot_30[0] = value->s32_538;
    FUN_000fc148(aux_ptr);
    FUN_003cb5d8(frame.slot_30, aux_ptr);
    FUN_000fc350(aux_ptr);
  }
  FUN_0010233c(((void *) value) + 0x34, ((void *) value) + 0x6c);
  FUN_00102378(((void *) value) + 0x34, ((void *) value) + 0x6c);
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cb61c_ptr, value->ptr_540);
  while (((void *) object_ptr) != ((void *) (&value->ptr_540)))
  {
    if (object_ptr->s8_c == '\0')
    {
      call_result = GT_LOAD_FN(Vcall_003cb61c_1, GT_LOAD_P(Vtable_003cb61c_obj1, ((LocalView_p2_b15_00_003cb61c_obj1 *) GT_LOAD_P(s32, object_ptr->ptr_8))->ptr_0)->ptr_8)(((LocalView_p2_b15_00_003cb61c_obj1 *) GT_LOAD_P(s32, object_ptr->ptr_8)));
      result = FUN_003b9828(value, call_result, GT_LOAD_P(s32, object_ptr->ptr_8));
      object_ptr->u8_c = result;
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cb61c_ptr, object_ptr->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003cb61c_ptr, object_ptr->ptr_0);
    }
  }

  return;
}
