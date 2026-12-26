/* GT PSP EBOOT 0x0028ba4c - leaf helper */
#include "p2r9g_b10_00.h"
void fn_str_mdeclvalue_0028ba4c(Arg0Object_953aa1 *value, void *value2, u32 value3)
{
  Frame_0028ba4c frame;
  u8 word;
  LocalView_p2r9g_b10_00_0028ba4c_tmp *object_ptr;
  u32 result;
  LocalView_p2r9g_b10_00_0028ba4c_tmp3 *item_ptr;
  u32 *aux_ptr;
  u32 call_result;
  u64 out_value;
  if (value3 == 7)
  {
    FUN_00427e98(value, value2);
    return;
  }
  if (GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028ba4c_1, value->ptr_70)->s8_8 == '\0')
  {
    result = value->u32_50;
  }
  else
    if (value3 < 7)
  {
    if (((1 << (value3 & 0x1f)) & 0x77U) == 0)
    {
      result = value->u32_50;
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp3, value->ptr_20);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004add54);
      }
      object_ptr = (void *) FUN_b338_00427010(((void *) object_ptr) + 0x24, value2);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp3, value->ptr_20);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004add54);
      }
      if (object_ptr != (((void *) item_ptr) + 0x28))
      {
        thunk_FUN_1a9a_00257a78(&frame.slot_84, ((void *) object_ptr) + 0x14);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84);
        if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
        {
          FUN_00257b7c(gen_str_004add60);
        }
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84);
        if (object_ptr->s8_20 == '\0')
        {
          if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
          {
            FUN_00257b7c(gen_str_004add60);
          }
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84);
          if (value3 != item_ptr->u32_14)
          {
            if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
            {
              FUN_70d5_00257b7c(gen_str_004add60, 0);
            }
            fn_str_mdeclmodule_002aacb0(&frame.slot_6c, object_ptr);
            object_ptr = (LocalView_p2r9g_b10_00_0028ba4c_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84)) + 24);
            if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
            {
              FUN_70d5_00257b7c(gen_str_004add60, 0x18);
              object_ptr = (LocalView_p2r9g_b10_00_0028ba4c_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84)) + 24);
              if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
              {
                FUN_70d5_00257b7c(gen_str_004add60, 0x18);
                object_ptr = (LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((__INTPTR_TYPE__) 0x18);
              }
            }
            FUN_00384f44(&frame.slot_80, object_ptr);
            if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
            {
              FUN_00257b7c(gen_str_004add60);
            }
            if ((((void *) (((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_80) + (-0xc))))) != gen_arru8_00570fd0) && ((object_ptr = (void *) FUN_0035c804(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_80) + (-4))), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
            {
              FUN_0038142c(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_80) + (-0xc))), frame.slot_88);
            }
            aux_ptr = (void *) (((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_6c) + (-0xc))));
            if ((aux_ptr != gen_arru32_00570fd0) && ((object_ptr = (void *) FUN_0035c804(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_6c) + (-4))), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
            {
              FUN_0038142c(aux_ptr, &frame.slot_89);
            }
          }
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84);
          if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
          {
            FUN_00257b7c(gen_str_004add60);
          }
          object_ptr->u8_20 = 1;
          if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
          {
            FUN_00257b7c(gen_str_004add60);
            result = value->u32_78;
          }
          else
          {
            result = value->u32_78;
          }
          FUN_003815e0((LocalView_p2r9g_b10_00_NestedView_0028ba4c_2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84)) + 24), ((void *) value) + 0x74);
          GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84)->u32_1c = result;
        }
        else
        {
          if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
          {
            FUN_70d5_00257b7c(gen_str_004add60, 0);
          }
          fn_str_mdeclmodule_002aacb0(&frame.slot_80, item_ptr);
          object_ptr = (LocalView_p2r9g_b10_00_0028ba4c_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84)) + 24);
          if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
          {
            FUN_70d5_00257b7c(gen_str_004add60, 0x18);
            object_ptr = (LocalView_p2r9g_b10_00_0028ba4c_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84)) + 24);
            if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
            {
              FUN_70d5_00257b7c(gen_str_004add60, 0x18);
              object_ptr = (LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((__INTPTR_TYPE__) 0x18);
            }
          }
          FUN_00384f44(&frame.slot_6c, object_ptr);
          if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_84) == 0)
          {
            FUN_00257b7c(gen_str_004add60);
          }
          aux_ptr = (void *) (((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_6c) + (-0xc))));
          if ((aux_ptr != gen_arru32_00570fd0) && ((object_ptr = (void *) FUN_0035c804(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_6c) + (-4))), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
          {
            FUN_0038142c(aux_ptr, &frame.slot_8a);
          }
          if ((((void *) (((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_80) + (-0xc))))) != gen_arru8_00570fd0) && ((object_ptr = (void *) FUN_0035c804(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_80) + (-4))), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
          {
            FUN_0038142c(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_80) + (-0xc))), &frame.slot_8b);
          }
        }
        FUN_002579ec(&frame.slot_84);
      }
      result = value->u32_50;
    }
  }
  else
  {
    result = value->u32_50;
  }
  object_ptr = (void *) FUN_f158_00426fbc(result, value2);
  if (((void *) (((u8 *) GT_LOAD_P(void, value->voidptr_50)) + 4)) == object_ptr)
  {
    frame.slot_68 = value3;
    if (value3 == 3)
    {
      GT_STORE_P(frame.slot_6c , (LocalView_p2r9g_b10_00_0028ba4c_tmp *) FUN_192f_00288424(value));
      result = value->u32_78;
      FUN_00384f44(&frame.slot_64, ((void *) value) + 0x74);
      call_result = value->u32_50;
      frame.slot_60 = result;
      FUN_422e_0026572c(frame.slot_48, value2);
      GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_6c));
      frame.slot_40 = frame.slot_68;
      FUN_00384f44(&frame.slot_3c, &frame.slot_64);
      frame.slot_38 = frame.slot_60;
      out_value = FUN_00427c8c(call_result, frame.slot_48);
      frame.slot_74 = (u32) out_value;
      GenStoreLE(&frame.slot_2c, 0, 1, (u64) ((u8) (((u64) out_value) >> 0x20)));
      frame.slot_70 = (u8) frame.slot_2c;
      frame.slot_30 = frame.slot_74;
      if (((void *) (((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_3c) + (-0xc))))) != gen_arru8_00570fd0)
      {
        frame.slot_2c = (s32) (((u64) out_value) >> 0x20);
        object_ptr = (void *) FUN_0035c804(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_3c) + (-4))), 0xffffffff);
        out_value = (((u64) frame.slot_2c) << 32) | ((u32) frame.slot_74);
        if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < 1)
        {
          FUN_0038142c(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_3c) + (-0xc))), &frame.slot_8c);
          out_value = (((u64) frame.slot_2c) << 32) | ((u32) frame.slot_74);
        }
      }
      frame.slot_2c = (u32) (((u64) out_value) >> 0x20);
      frame.slot_74 = (u32) out_value;
      FUN_1eba_00265d68(frame.slot_48);
      if (((void *) (((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_64) + (-0xc))))) == gen_arru8_00570fd0)
      {
        return;
      }
      if (gt_gen_xadd_0035c804(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_64) + (-4))), 0xffffffff) < 1)
      {
        FUN_0038142c(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_64) + (-0xc))), &frame.slot_8d);
        return;
      }
      return;
    }
    GT_STORE_P(frame.slot_6c , (LocalView_p2r9g_b10_00_0028ba4c_tmp *) FUN_192f_00288384(value));
    result = value->u32_78;
    FUN_00384f44(&frame.slot_64, ((void *) value) + 0x74);
    call_result = GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028ba4c_3, value->ptr_58)->u32_8;
    frame.slot_60 = result;
    FUN_422e_0026572c(frame.slot_5c, value2);
    GT_STORE_P(frame.slot_58 , (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_6c));
    frame.slot_54 = frame.slot_68;
    FUN_00384f44(&frame.slot_50, &frame.slot_64);
    frame.slot_4c = frame.slot_60;
    out_value = FUN_00427c8c(call_result, frame.slot_5c);
    frame.slot_7c = (u32) out_value;
    GenStoreLE(&frame.slot_2c, 0, 1, (u64) ((u8) (((u64) out_value) >> 0x20)));
    frame.slot_78 = (u8) frame.slot_2c;
    frame.slot_30 = frame.slot_7c;
    if (((void *) (((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_50) + (-0xc))))) != gen_arru8_00570fd0)
    {
      frame.slot_2c = (s32) (((u64) out_value) >> 0x20);
      object_ptr = (void *) FUN_0035c804(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_50) + (-4))), 0xffffffff);
      out_value = (((u64) frame.slot_2c) << 32) | ((u32) frame.slot_7c);
      if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < 1)
      {
        FUN_0038142c(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_50) + (-0xc))), &frame.slot_8e);
        out_value = (((u64) frame.slot_2c) << 32) | ((u32) frame.slot_7c);
      }
    }
    frame.slot_2c = (u32) (((u64) out_value) >> 0x20);
    frame.slot_7c = (u32) out_value;
    FUN_1eba_00265d68(frame.slot_5c);
    if (((void *) (((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_64) + (-0xc))))) == gen_arru8_00570fd0)
    {
      return;
    }
    if (gt_gen_xadd_0035c804(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_64) + (-4))), 0xffffffff) < 1)
    {
      FUN_0038142c(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_64) + (-0xc))), &frame.slot_8f);
      return;
    }
    return;
  }
  switch (object_ptr->u32_18)
  {
    case 0:

    case 2:

    case 3:

    case 4:

    case 6:
      goto label_1;

    case 1:
      word = (value3 != 5) && (value3 != 1);
      break;

    case 5:
      word = value3 != 5;
      break;

    case 7:

    case 8:
      return;

    default:
      goto label_2;

  }

  if (word)
  {
    label_1:
    FUN_1250_00384f44(&frame.slot_6c, (LocalView_p2r9g_b10_00_0028ba4c_tmp *) (((u8 *) object_ptr) + 0x1c));

    if ((((void *) (((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_6c) + (-0xc))))) != gen_arru8_00570fd0) && ((object_ptr = (void *) FUN_0035c804(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_6c) + (-4))), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
    {
      FUN_0038142c(((LocalView_p2r9g_b10_00_0028ba4c_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028ba4c_tmp, frame.slot_6c) + (-0xc))), &frame.slot_90);
    }
  }
  label_2:
  return;

}
/* gt-local-literal: compiler-generated switch jump table */
