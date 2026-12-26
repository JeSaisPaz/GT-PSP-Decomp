/* GT PSP EBOOT 0x001b98ec - leaf helper */
#include "p2r9g_b06_00.h"
u32 fn_str_mmanager_001b98ec(Arg0Object_895f21 *value, Arg1Object_86b5cd *object2, void *value3)
{
  Frame_001b98ec frame;
  LocalView_p2r9g_b06_00_001b98ec_tmp *object_ptr;
  s32 *aux_ptr;
  LocalView_p2r9g_b06_00_001b98ec_tmp2 *item_ptr;
  void *temp_ptr;
  void *call_ptr;
  u32 word;
  LocalView_p2r9g_b06_00_001b98ec_ptr2 *node_ptr;
  FnPtr_001b98ec_ptr3 data_word;
  u32 result;
  Vtable_001b98ec_object2 *record_ptr;
  if (value->s32_5c == 0)
  {
    node_ptr = (void *) (&frame.slot_5c);
    thunk_FUN_d970_00257ab8(node_ptr, gen_arrs32_004f2ed8);
    if (((void *) object2) != node_ptr)
    {
      FUN_00257ad8(object2, frame.slot_5c);
    }
  }
  else
  {
    item_ptr = (void *) FUN_003fa8d8(value->s32_5c, value3);
    if (((void *) (((u8 *) GT_LOAD_P(void, value->voidptr_5c)) + 4)) != item_ptr)
    {
      thunk_FUN_00257a78(&frame.slot_4c, ((void *) item_ptr) + 0x14);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_4c);
      if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_4c) == 0)
      {
        FUN_00257b7c(gen_str_004a1ce4);
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_4c);
      result = item_ptr->u32_48;
      if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_4c) == 0)
      {
        FUN_00257b7c(gen_str_004a1ce4);
      }
      if (((void *) object2) == ((void *) (&object_ptr->u32_68)))
      {
        item_ptr = (void *) GT_LOAD_P(Vtable_001b98ec_object2, object2->ptr_0);
      }
      else
      {
        FUN_00257ad8(object2, object_ptr->u32_68);
        item_ptr = (void *) GT_LOAD_P(Vtable_001b98ec_object2, object2->ptr_0);
      }
      if (item_ptr == 0)
      {
        FUN_001c5c34(&frame.slot_48);
        temp_ptr = (void *) thunk_FUN_001b9608(value);
        FUN_001b6c14(&frame.slot_44);
        FUN_001af9dc(frame.slot_40, temp_ptr);
        FUN_002a0748(&frame.slot_50, frame.slot_40);
        FUN_003815e0(frame.slot_40, &frame.slot_50);
        if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_50), gen_arru8_00570fd0))
        {
          FUN_0038142c(((LocalView_p2r9g_b06_00_001b98ec_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_50) + (-0xc))), frame.slot_5f);
        }
        fn_str_basic_string_append_003ead1c(frame.slot_40, gen_arru8_004a1dbc, 1);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_4c);
        if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_4c) == 0)
        {
          FUN_00257b7c(gen_str_004a1ce4);
        }
        call_ptr = (void *) FUN_001f8900(item_ptr);
        FUN_00385054(frame.slot_40, call_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_48);
        if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_48) == 0)
        {
          FUN_00257b7c(gen_str_004a1d54);
        }
        FUN_001c443c(item_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_48);
        if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_48) == 0)
        {
          FUN_00257b7c(gen_str_004a1d54);
        }
        FUN_001af484(frame.slot_54, temp_ptr);
        fn_str_mcomposite_001c4294(item_ptr, frame.slot_54);
        FUN_002579ec(frame.slot_54);
        item_ptr = (void *) fn_str_mmanager_001c5ce4(frame.slot_40, &frame.slot_44);
        if (item_ptr != 0)
        {
          FUN_001b4f38(result, GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44), GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_4c));
          FUN_002795fc(value, object2, value3);
          if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_4c) == 0)
          {
            FUN_00257b7c(gen_str_004a1ce4);
          }
          if (object2 != ((void *) (((LocalView_p2r9g_b06_00_001b98ec_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_4c) + 0x68)))))
          {
            FUN_b3b3_00257ad8((void *) (((LocalView_p2r9g_b06_00_001b98ec_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_4c) + 0x68))), (void *) ((__INTPTR_TYPE__) object2->s32_0));
          }
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44);
          if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44) == 0)
          {
            FUN_00257b7c(gen_str_004a1cb0);
            item_ptr = 0;
          }
          else
          {
            record_ptr = (void *) GT_LOAD_P(Vtable_001b98ec_ptr2, GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44)->ptr_0);
          }
          GT_LOAD_FN(Vcall_001b98ec_1, record_ptr->ptr_12c)(node_ptr);
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44);
          if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44) == 0)
          {
            FUN_00257b7c(gen_str_004a1cb0);
            item_ptr = 0;
          }
          else
          {
            record_ptr = (void *) GT_LOAD_P(Vtable_001b98ec_ptr2, GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44)->ptr_0);
          }
          GT_LOAD_FN(Vcall_001b98ec_1, record_ptr->ptr_130)(node_ptr);
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44);
          word = value->u32_60;
          if ((word & 0x20) != 0)
          {
            if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44) == 0)
            {
              FUN_00257b7c(gen_str_004a1cb0);
            }
            aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44);
            data_word = (FnPtr_001b98ec_ptr3) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001b98ec_ptr3, GT_LOAD_P(Vtable_001b98ec_ptr2, node_ptr->ptr_0)->ptr_150));
            if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44) == 0)
            {
              FUN_00257b7c(gen_str_004a1cb0);
            }
            result = FUN_001b723c(aux_ptr);
            (*data_word)(node_ptr, result);
            word = value->u32_60;
          }
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44);
          if ((word & 0x80) != 0)
          {
            if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44) == 0)
            {
              FUN_00257b7c(gen_str_004a1cb0);
            }
            data_word = (FnPtr_001b98ec_ptr3) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001b98ec_ptr3, GT_LOAD_P(Vtable_001b98ec_ptr2, node_ptr->ptr_0)->ptr_160));
            if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44) == 0)
            {
              FUN_00257b7c(gen_str_004a1cb0);
            }
            result = FUN_001b9668(GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_ptr2, frame.slot_44));
            (*data_word)(node_ptr, result);
          }
        }
        if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_48) == 0)
        {
          FUN_00257b7c(gen_str_004a1d54);
        }
        FUN_001c43a4(GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_48));
        if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_40[0]), gen_arru8_00570fd0))
        {
          FUN_0038142c(((LocalView_p2r9g_b06_00_001b98ec_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b98ec_tmp2, frame.slot_40[0]) + (-0xc))), &frame.slot_60);
        }
        FUN_002579ec(&frame.slot_44);
        FUN_002579ec(&frame.slot_48);
      }
      return FUN_002579ec(&frame.slot_4c);
    }
    node_ptr = (void *) (&frame.slot_58);
    thunk_FUN_d970_00257ab8(node_ptr, gen_arrs32_004f2ed8);
    if (((void *) object2) != node_ptr)
    {
      FUN_00257ad8(object2, frame.slot_58);
    }
  }
  return FUN_002579ec(node_ptr);
}
