/* GT PSP EBOOT 0x0022ed14 - leaf helper */
#include "g2m_b08.h"
u32 fn_str_mdomnode_0022ed14(Arg0Object_25c1c0 *object, u32 value2, Arg2Object_9eba0d *object3)
{
  Frame_0022ed14 frame;
  void *aux_ptr;
  void *temp_ptr;
  u32 *call_ptr;
  LocalView_g2m_b08_0022ed14_ptr2 *object_ptr;
  void *data_ptr;
  GT_STORE_P(frame.slot_3c , (void *) (((void *) object) + 0x408));
  GT_STORE_P(frame.slot_40 , (void *) object);
  thunk_FUN_00257a78(&frame.slot_4c, (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_40c)) + (-4)));
  FUN_0023f1f8(&frame.slot_48);
  if (frame.slot_4c == 0)
  {
    FUN_00257b7c(gen_str_004a8c60);
  }
  FUN_00381eb8(&frame.slot_50, value2, frame.slot_5b);
  fn_str_mdomnodelist_0023ef54(frame.slot_4c, &frame.slot_50, &frame.slot_48);
  if ((GT_LOAD_P(u8, frame.slot_50) + (-0xc)) == gen_arru8_00570fd0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
  }
  else
  {
    if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_50) + (-4), 0xffffffff) < 1)
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_50) + (-0xc), &frame.slot_5e);
      aux_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
    }
  }
  if (aux_ptr != 0)
  {
    object_ptr = (void *) object3;
    aux_ptr = (void *) ((__INTPTR_TYPE__) 8);
    temp_ptr = 0;
    while (1)
    {
      data_ptr = aux_ptr;
      FUN_0023f1f8(&frame.slot_44);
      aux_ptr = (void *) GT_LOAD_P(void, frame.slot_44);
      if (GT_LOAD_P(void, frame.slot_44) == 0)
      {
        FUN_00257b7c(gen_str_004a8c60);
      }
      FUN_00381eb8(&frame.slot_54, *((u32 *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) object3))) + 4)), &frame.slot_5c);
      FUN_003815e0((void *) (((u8 *) aux_ptr) + 0x44), &frame.slot_54);
      call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_54) + (-0xc));
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_54), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_5f);
      }
      aux_ptr = (void *) GT_LOAD_P(void, frame.slot_48);
      if (GT_LOAD_P(void, frame.slot_48) == 0)
      {
        FUN_00257b7c(gen_str_004a8c60);
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      }
      else
      {
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      }
      FUN_b23f_00381eb8(&frame.slot_58, temp_ptr, &frame.slot_5d);
      FUN_0023f0a8(aux_ptr, &frame.slot_58, &frame.slot_44);
      call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_58) + (-0xc));
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_58), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_60);
      }
      object_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) data_ptr) + (u32) (__UINTPTR_TYPE__) object3)));
      FUN_002579ec(&frame.slot_44);
      if (object_ptr->s32_0 == 0)
        break;
      aux_ptr = ((u8 *) data_ptr) + 8;
      temp_ptr = data_ptr;
    }

  }
  aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b08_NestedView_0022ed14_1, frame.slot_3c)->voidptr_4);
  if (aux_ptr == GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b08_NestedView_0022ed14_1, frame.slot_3c)->voidptr_8))
  {
    fn_str_vector_m_insert_aux_00416be0(GT_LOAD_P(LocalView_g2m_b08_NestedView_0022ed14_1, frame.slot_3c), GT_LOAD_P(void, GT_LOAD_P(Arg0Object_25c1c0, frame.slot_40)->voidptr_40c), &frame.slot_48);
  }
  else
  {
    temp_ptr = 0;
    if (aux_ptr != 0)
    {
      thunk_FUN_4c0f_0023cc24(aux_ptr, &frame.slot_48);
      temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b08_NestedView_0022ed14_1, frame.slot_3c)->voidptr_4);
    }
    GT_STORE_P(GT_LOAD_P(LocalView_g2m_b08_NestedView_0022ed14_1, frame.slot_3c)->ptr_4 , (void *) (((u8 *) temp_ptr) + 4));
  }
  (*(u8 *) (void *) &GT_LOAD_P(Arg0Object_25c1c0, frame.slot_40)->u32_0) = 1;
  ((u8 *) GT_LOAD_P(Arg0Object_25c1c0, frame.slot_40))[8] = 0;
  GT_LOAD_P(Arg0Object_25c1c0, frame.slot_40)->u32_4 = 0;
  FUN_002579ec(&frame.slot_48);
  return FUN_4202_002579ec(&frame.slot_4c);
}
