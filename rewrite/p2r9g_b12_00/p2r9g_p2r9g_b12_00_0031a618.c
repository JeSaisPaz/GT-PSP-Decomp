/* GT PSP EBOOT 0x0031a618 - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_0031a618(u32 value, void *value2)
{
  Frame_0031a618 frame;
  LocalView_p2r9g_b12_00_0031a618_ptr *object_ptr;
  void *aux_ptr;
  u32 result;
  s32 state;
  LocalView_p2r9g_b12_00_0031a618_tmp4 *item_ptr;
  u32 *temp_ptr;
  void *call_ptr;
  u32 *data_ptr;
  u32 offset;
  FUN_003304e0(gen_arru8_00564b00);
  FUN_00470a68(&frame.slot_4c, value, frame.slot_56);
  if (value2 == 0)
  {
    object_ptr = (void *) FUN_0044a950(gen_arru8_00564ae8, &frame.slot_4c);
    if (((void *) object_ptr) == gen_arru32_00564aec)
      goto label_1;
    item_ptr = (void *) FUN_0035b444(object_ptr, gen_arru32_00564aec);
    object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_ptr, item_ptr->ptr_14)) + (-0xc));
    if (((void *) object_ptr) == gen_arru32_00573498)
    {
      label_2:
      aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_10);

    }
    else
    {
      if (gt_gen_xadd_0035c804((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_ptr, item_ptr->ptr_14)) + (-4)), 0xffffffff) < 1)
      {
        thunk_FUN_00360654(object_ptr, &frame.slot_5e);
        goto label_2;
      }
      aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_10);
    }
    if ((((void *) (((u8 *) aux_ptr) + (-0xc))) != gen_arru8_00573498) && ((state = FUN_643a_0035c804((void *) (((u8 *) aux_ptr) + (-4)), 0xffffffff), state < 1)))
    {
      thunk_FUN_00360654((void *) (((u8 *) aux_ptr) + (-0xc)), &frame.slot_5f);
    }
    FUN_00360654(item_ptr);
    gen_data_00564afc = gen_data_00564afc + (-1);
    goto label_1;
  }
  FUN_b23f_00470a68(&frame.slot_48, value2, &frame.slot_57);
  FUN_00470a68(&frame.slot_50, value, &frame.slot_58);
  object_ptr = (void *) FUN_0044af88(gen_arru8_00564ae8, &frame.slot_50);
  if (((void *) object_ptr) == gen_arru32_00564aec)
  {
    label_3:
    GT_STORE_P(frame.slot_54 , (void *) gen_arru8_005734a4);

    FUN_0047064c(&frame.slot_3c, &frame.slot_50);
    FUN_0047064c(frame.slot_38, &frame.slot_54);
    object_ptr = (void *) FUN_0044acb0(gen_arru8_00564ae8, object_ptr, &frame.slot_3c);
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_38[0]), gen_arru8_00573498))
    {
      thunk_FUN_00360654(((LocalView_p2r9g_b12_00_0031a618_tmp4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_38[0]) + (-0xc))), &frame.slot_59);
    }
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_3c), gen_arru8_00573498))
    {
      thunk_FUN_00360654(((LocalView_p2r9g_b12_00_0031a618_tmp4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_3c) + (-0xc))), &frame.slot_5a);
    }
    data_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_54)) + (-0xc));
    if ((data_ptr != gen_arru32_00573498) && ((item_ptr = (void *) FUN_f2d4_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_54)) + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) item_ptr)) < 1)))
    {
      thunk_FUN_00360654(data_ptr, &frame.slot_5b);
    }
  }
  else
  {
    call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((LocalView_p2r9g_b12_00_0031a618_tmp4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_50) + (-0xc))))));
    frame.slot_44 = (u32) ((__UINTPTR_TYPE__) call_ptr);
    offset = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_10) + (-0xc)));
    temp_ptr = &frame.slot_40;
    if (((u32) ((__UINTPTR_TYPE__) call_ptr)) <= offset)
    {
      temp_ptr = &frame.slot_44;
    }
    frame.slot_40 = offset;
    aux_ptr = gt_ptr_from_u32((u32) FUN_00332170(GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_50), GT_LOAD_P(u8, object_ptr->ptr_10), *temp_ptr));
    item_ptr = (LocalView_p2r9g_b12_00_0031a618_tmp4 *) (((u8 *) call_ptr) - offset);
    if (aux_ptr != 0)
    {
      item_ptr = aux_ptr;
    }
    if (((s32) ((__UINTPTR_TYPE__) item_ptr)) < 0)
      goto label_3;
  }
  result = FUN_00331f60(value2);
  fn_str_basic_string_assign_00470dd8(((void *) object_ptr) + 0x14, value2, result);
  if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_50), gen_arru8_00573498))
  {
    thunk_FUN_00360654(((LocalView_p2r9g_b12_00_0031a618_tmp4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_50) + (-0xc))), &frame.slot_5c);
  }
  if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_48), gen_arru8_00573498))
  {
    thunk_FUN_00360654(((LocalView_p2r9g_b12_00_0031a618_tmp4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_48) + (-0xc))), &frame.slot_5d);
  }
  label_1:
  if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_4c), gen_arru8_00573498))
  {
    thunk_FUN_00360654(((LocalView_p2r9g_b12_00_0031a618_tmp4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0031a618_tmp4, frame.slot_4c) + (-0xc))), &frame.slot_60);
  }

  return FUN_0033057c(gen_arru8_00564b00);
}
