/* GT PSP EBOOT 0x0023d554 - leaf helper */
#include "p3_alclean_04.h"
Arg0Object_1e11a6 *p3al_p3_alclean_04_0023d554(Arg0Object_1e11a6 *object, Arg1Object_f31303 *value2)
{
  Frame_0023d554 frame;
  LocalView_p3_alclean_04_0023d554_tmp *object_ptr;
  void *aux_ptr;
  s32 offset;
  void *cursor;
  FUN_00294a70(object);
  for (cursor = GT_LOAD_P(void, value2->voidptr_38); (((void *) value2) + 0x30) != cursor; cursor = thunk_FUN_0035b100(cursor))
  {
    object_ptr = GT_LOAD_P(LocalView_p3_alclean_04_0023d554_tmp, object->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a9bf4);
    }
    FUN_002692d4(frame.slot_30, cursor + 0x10);
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_18);
    if (aux_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
    {
      fn_str_vector_m_insert_aux_0038603c(((void *) object_ptr) + 0x14, aux_ptr, frame.slot_30);
    }
    else
    {
      offset = 0;
      if (aux_ptr != 0)
      {
        thunk_FUN_b3b3_00272abc(aux_ptr, frame.slot_30);
        offset = object_ptr->s32_18;
      }
      object_ptr->s32_18 = offset + 4;
    }
    FUN_002579ec(frame.slot_30);
  }

  return object;
}
