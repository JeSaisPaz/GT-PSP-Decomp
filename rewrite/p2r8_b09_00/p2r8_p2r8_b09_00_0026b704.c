/* GT PSP EBOOT 0x0026b704 - leaf helper */
#include "p2r8_b09_00.h"
u32 p2r8_p2r8_b09_00_0026b704(s32 *object, void *value2, s32 value3, Arg3Object_d92d33 *object4)
{
  Frame_0026b704 frame;
  LocalView_p2r8_b09_00_0026b704_tmp *object_ptr;
  void *aux_ptr;
  s32 offset;
  LocalView_p2r8_b09_00_0026b704_ptr *item_ptr;
  if (value3 == 1)
  {
    FUN_00268410(&frame.slot_24, value2);
    if (GT_LOAD_P(LocalView_p2r8_b09_00_0026b704_tmp, frame.slot_24) == 0)
    {
      FUN_00257b7c(gen_str_004ac754);
      item_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_0026b704_ptr, object4->ptr_0);
    }
    else
    {
      item_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_0026b704_ptr, object4->ptr_0);
    }
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac6b8);
      object_ptr = 0;
    }
    else
    {
      (void) object_ptr;
    }
    GT_LOAD_FN(Vcall_0026b704_1, GT_LOAD_P(Vtable_0026b704_ptr, item_ptr->ptr_0)->ptr_c)(&frame.slot_2c, item_ptr);
    FUN_0026b4d8(&frame.slot_28, GT_LOAD_P(LocalView_p2r8_b09_00_0026b704_tmp, frame.slot_24), &frame.slot_2c);
    if (object != (&frame.slot_28))
    {
      FUN_56a5_00257ad8(object, frame.slot_28);
    }
    FUN_4202_002579ec(&frame.slot_28);
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r8_b09_00_0026b704_tmp, frame.slot_2c), gen_arru8_00570fd0))
    {
      FUN_0038142c(((LocalView_p2r8_b09_00_0026b704_tmp *) ((void *) GT_LOAD_P(LocalView_p2r8_b09_00_0026b704_tmp, frame.slot_2c) + (-0xc))), frame.slot_30);
    }
  }
  else
  {
    FUN_00294a70(&frame.slot_24);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_0026b704_tmp, frame.slot_24);
    if (GT_LOAD_P(LocalView_p2r8_b09_00_0026b704_tmp, frame.slot_24) == 0)
    {
      FUN_00257b7c(gen_str_004ac774);
    }
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_18);
    if (aux_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
    {
      fn_str_vector_m_insert_aux_b23f_0038603c(((void *) object_ptr) + 0x14, GT_LOAD_P(void, object_ptr->voidptr_18), value2);
    }
    else
    {
      offset = 0;
      if (aux_ptr != 0)
      {
        thunk_FUN_e187_00272abc(aux_ptr, value2);
        offset = object_ptr->s32_18;
      }
      object_ptr->s32_18 = offset + 4;
    }
    if (((void *) object) != (&frame.slot_24))
    {
      FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p2r8_b09_00_0026b704_tmp, frame.slot_24));
    }
  }
  return FUN_002579ec(&frame.slot_24);
}
