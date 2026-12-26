/* GT PSP EBOOT 0x00405224 - leaf helper */
#include "p2r9g_b16_00.h"
void p2r9g_p2r9g_b16_00_00405224(Arg0Object_0b8395 *value, Arg1Object_db9517 *object2)
{
  Frame_00405224 frame;
  u32 offset;
  void *aux_ptr;
  LocalView_p2r9g_b16_00_00405224_ptr *object_ptr;
  u32 *temp_ptr;
  void *call_ptr;
  s32 state;
  void *data_ptr;
  data_ptr = (void *) GT_LOAD_P(void, value->voidptr_8);
  if (((s32) ((__INTPTR_TYPE__) data_ptr)) < 1)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00405224_ptr, value->ptr_c);
    aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
    data_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) aux_ptr) - object_ptr->s32_0)))) >> 3));
    if (((u32) ((__UINTPTR_TYPE__) data_ptr)) < 2)
    {
      fn_str_vector_m_fill_insert_fix75c3dc_003ed768(object_ptr, aux_ptr, 1 - ((s32) ((__INTPTR_TYPE__) data_ptr)), frame.slot_5c);
      temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00405224_ptr, value->ptr_c);
    }
    else
    {
      FUN_003ed080(object_ptr, (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + 8), aux_ptr);
      temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00405224_ptr, value->ptr_c);
    }
    frame.slot_40 = *temp_ptr;
    GT_STORE_P(frame.slot_48 , (void *) gen_arru8_00570fdc);
    GT_STORE_P(frame.slot_4c , (void *) gen_tbl_004c9a08);
    frame.slot_44 = 0xffffffff;
    FUN_001725c0(&frame.slot_4c, object2);
    temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc));
    GT_STORE_P(frame.slot_4c , (void *) gen_tbl_004c9990);
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_48), gen_arru32_00570fd0))
    {
      FUN_0038142c(temp_ptr, &frame.slot_60);
    }
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00405224_ptr, value->ptr_c);
    offset = (object_ptr->s32_4 - object_ptr->s32_0) >> 3;
    if (((u32) ((__UINTPTR_TYPE__) data_ptr)) < offset)
    {
      FUN_6c6e_003ed080(object_ptr, (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (((s32) ((__INTPTR_TYPE__) data_ptr)) * 8)), gt_ptr_from_u32((u32) object_ptr->s32_4));
    }
    else
    {
      fn_str_vector_m_fill_insert_994a_fix5eae01_003ed768(object_ptr, object_ptr->s32_4, ((u8 *) data_ptr) - offset, frame.slot_54);
    }
    offset = 0;
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00405224_ptr, value->ptr_c);
    while (1)
    {
      GT_STORE_P(frame.slot_48 , (void *) gen_arru8_00570fdc);
      frame.slot_40 = object_ptr->s32_0 + (offset * 8);
      frame.slot_44 = 0xffffffff;
      GT_STORE_P(frame.slot_4c , (void *) gen_tbl_004c9a08);
      offset = offset + 1;
      GT_LOAD_FN(Vcall_00405224_1, GT_LOAD_P(Vtable_00405224_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_4c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
      GT_STORE_P(frame.slot_4c , (void *) gen_tbl_004c9990);
      temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc));
      if (temp_ptr != gen_arru32_00570fd0)
      {
        state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_48) + (-4), 0xffffffff);
        if (state < 1)
        {
          FUN_0038142c(temp_ptr, frame.slot_5f);
        }
      }
      if (((u32) ((__UINTPTR_TYPE__) data_ptr)) == offset)
        break;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b16_00_00405224_ptr, value->ptr_c);
    }

  }
  return;
}
