/* GT PSP EBOOT 0x002149c0 - leaf helper */
#include "p2r9g_b08_00.h"
void fn_str_mwidget_002149c0(Arg0Object_3e1ea5 *value, s32 value2)
{
  Frame_002149c0 frame;
  s32 state;
  LocalView_p2r9g_b08_00_002149c0_tmp2 *object_ptr;
  u32 offset;
  u32 delta;
  u32 *aux_ptr;
  u32 *temp_ptr;
  s32 status;
  Vtable_002149c0_tmp6 *item_ptr;
  item_ptr = ((void *) value) + 4;
  FUN_00384f44(&frame.slot_4c, item_ptr);
  FUN_00381eb8(&frame.slot_60, gen_arru8_004a5c48, frame.slot_67);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_4c);
  delta = *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_4c)) + (-0xc)));
  frame.slot_44 = delta;
  offset = *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_60)) + (-0xc)));
  frame.slot_48 = offset;
  aux_ptr = &frame.slot_48;
  if (delta <= offset)
  {
    aux_ptr = &frame.slot_44;
  }
  state = FUN_db63_00332170(GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_4c), GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_60), *aux_ptr);
  status = delta - offset;
  if (state != 0)
  {
    status = state;
  }
  if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_60)) + (-0xc))) != gen_arru8_00570fd0)
  {
    if (gt_gen_xadd_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_60)) + (-4), 0xffffffff) < 1)
    {
      FUN_0038142c(((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_60)) + (-0xc), &frame.slot_68);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_4c);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_4c);
    }
  }
  if (((((void *) object_ptr) + (-12)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(((void *) object_ptr) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(((void *) object_ptr) + (-12), &frame.slot_69);
  }
  if (status != 0)
  {
    FUN_00384f44(&frame.slot_50, item_ptr);
    FUN_00381eb8(&frame.slot_64, gen_str_004a5c4c, &frame.slot_6a);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_50);
    delta = *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_50)) + (-0xc)));
    frame.slot_48 = delta;
    offset = *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_64)) + (-0xc)));
    aux_ptr = &frame.slot_44;
    if (delta <= offset)
    {
      aux_ptr = &frame.slot_48;
    }
    frame.slot_44 = offset;
    state = FUN_db63_00332170(GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_50), GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_64), *aux_ptr);
    status = delta - offset;
    if (state != 0)
    {
      status = state;
    }
    if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_64)) + (-0xc))) != gen_arru8_00570fd0)
    {
      if (gt_gen_xadd_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_64)) + (-4), 0xffffffff) < 1)
      {
        FUN_0038142c(((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_64)) + (-0xc), &frame.slot_6b);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_50);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_50);
      }
    }
    if (((((void *) object_ptr) + (-12)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(((void *) object_ptr) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c((LocalView_p2r9g_b08_00_002149c0_tmp2 *) (((u8 *) object_ptr) + (-0xc)), &frame.slot_6c);
    }
    if (status == 0)
    {
      GT_STORE_P(frame.slot_40 , (void *) gen_arru8_00570fdc);
      FUN_00183a74(value2, &frame.slot_40);
      object_ptr = (void *) FUN_dcd8_00183a74(value2, &frame.slot_40);
      if (object_ptr == ((void *) ((__INTPTR_TYPE__) 0x102)))
      {
        FUN_002a0748(frame.slot_3c, value2 + 4);
        fn_str_basic_string_append_003ead1c(frame.slot_3c, gen_arru8_004a5c58, 1);
        FUN_00385054(frame.slot_3c, &frame.slot_40);
        fn_str_basic_string_append_003ead1c(frame.slot_3c, gen_str_004a5c5c, 8);
        object_ptr = (void *) fn_str_mmanager_001c5ce4(frame.slot_3c, GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, value->ptr_c));
        if (object_ptr != 0)
        {
          object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, value->ptr_c)->voidptr_0);
          if (object_ptr == 0)
          {
            FUN_00257b7c(gen_str_004a5c68);
            offset = 0xae028504;
          }
          else
          {
            offset = object_ptr->u32_60;
          }
          object_ptr->u32_60 = offset | 0x10;
        }
        FUN_0018282c(value2, 1);
        if (((((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_3c[0])) + (-0xc)) != gen_arru8_00570fd0) && ((object_ptr = (void *) FUN_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_3c[0])) + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
        {
          FUN_0038142c(((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_3c[0])) + (-0xc), &frame.slot_6d);
        }
      }
      temp_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_40)) + (-0xc));
      if ((temp_ptr != gen_arru32_00570fd0) && ((object_ptr = (void *) FUN_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_40)) + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
      {
        FUN_0038142c(temp_ptr, &frame.slot_6e);
      }
    }
    else
    {
      GT_STORE_P(frame.slot_3c[0] , (void *) gen_arru8_00570fdc);
      FUN_00183a74(value2, frame.slot_3c);
      temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, value->ptr_c);
      FUN_001c5c34(&frame.slot_58);
      if (frame.slot_58 == 0)
      {
        FUN_00257b7c(gen_str_004a5c70);
      }
      FUN_00384f44(&frame.slot_5c, item_ptr);
      FUN_001c319c(&frame.slot_54, frame.slot_58, &frame.slot_5c);
      if (temp_ptr != (&frame.slot_54))
      {
        FUN_00257ad8(temp_ptr, frame.slot_54);
      }
      FUN_002579ec(&frame.slot_54);
      if ((((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_5c)) + (-0xc))) != gen_arru8_00570fd0) && ((object_ptr = (void *) FUN_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_5c)) + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
      {
        FUN_0038142c(((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_5c)) + (-0xc), &frame.slot_6f);
      }
      FUN_4202_002579ec(&frame.slot_58);
      if (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, value->ptr_c)->voidptr_0) != 0)
      {
        GT_LOAD_FN(Vcall_002149c0_1, GT_LOAD_P(Vtable_002149c0_obj1, ((LocalView_p2r9g_b08_00_002149c0_obj1 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, value->ptr_c)->voidptr_0))->ptr_0)->ptr_128)(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, value->ptr_c)->voidptr_0));
        while (object_ptr = (void *) FUN_dcd8_00183a74(value2, frame.slot_3c), (object_ptr != ((void *) ((__INTPTR_TYPE__) (-1)))) && (object_ptr != ((void *) ((__INTPTR_TYPE__) 0x7d))))
        {
          object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, value->ptr_c)->voidptr_0);
          if (object_ptr == 0)
          {
            FUN_00257b7c(gen_str_004a5c68);
            item_ptr = (Vtable_002149c0_tmp6 *) ((__INTPTR_TYPE__) (-0x5040fff8));
          }
          else
          {
            item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_38);
          }
          object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_002149c0_2, item_ptr->ptr_8)((LocalView_p2r9g_b08_00_002149c0_tmp2 *) (((u8 *) object_ptr) + 0x38), value2, frame.slot_3c));
          if (object_ptr == 0)
          {
            FUN_0018282c(value2, 0);
          }
        }

      }
      temp_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_3c[0])) + (-0xc));
      if ((temp_ptr != gen_arru32_00570fd0) && ((object_ptr = (void *) FUN_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b08_00_002149c0_tmp2, frame.slot_3c[0])) + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
      {
        FUN_0038142c(temp_ptr, &frame.slot_70);
      }
    }
  }
  return;
}
