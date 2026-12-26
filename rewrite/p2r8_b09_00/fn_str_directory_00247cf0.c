/* GT PSP EBOOT 0x00247cf0 - leaf helper */
#include "p2r8_b09_00.h"
void fn_str_directory_00247cf0(s32 *object, s32 value2, Arg2Object_9bac33 *object3)
{
  Frame_00247cf0 frame;
  u32 *aux_ptr;
  LocalView_p2r8_b09_00_00247cf0_tmp *object_ptr;
  void *temp_ptr;
  s32 offset;
  LocalView_p2r8_b09_00_00247cf0_ptr2 *item_ptr;
  s32 delta;
  if (0 < value2)
  {
    item_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_00247cf0_ptr2, object3->ptr_0);
    GT_STORE_P(frame.slot_38 , object);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004aad38);
      delta = 0;
    }
    else
    {
      (void) delta;
    }
    GT_LOAD_FN(Vcall_00247cf0_1, GT_LOAD_P(Vtable_00247cf0_ptr2, item_ptr->ptr_0)->ptr_c)(&frame.slot_50, item_ptr);
    frame.slot_3c = FUN_0030b82c(GT_LOAD_P(u8, frame.slot_50));
    if (0 < frame.slot_3c)
    {
      GT_STORE_P(frame.slot_40 , FUN_0036061c(frame.slot_3c << 6));
      FUN_0030b838(GT_LOAD_P(u8, frame.slot_50), GT_LOAD_P(LocalView_p2r8_b09_00_00247cf0_ptr2, frame.slot_40), frame.slot_3c);
      FUN_00294a70(&frame.slot_4c);
      delta = 0;
      item_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_00247cf0_ptr2, frame.slot_40);
      do
      {
        thunk_FUN_0027d3f4(frame.slot_48);
        aux_ptr = FUN_00267be8(frame.slot_48, gen_arru8_004ab034);
        FUN_00381eb8(&frame.slot_58, ((void *) item_ptr) + 0xc, frame.slot_86);
        FUN_002692d4(&frame.slot_54, &frame.slot_58);
        if (aux_ptr != (&frame.slot_54))
        {
          FUN_00257ad8(aux_ptr, frame.slot_54);
        }
        FUN_002579ec(&frame.slot_54);
        aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_58) + (-0xc));
        if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_58), gen_arru32_00570fd0))
        {
          FUN_0038142c(aux_ptr, &frame.slot_8b);
        }
        FUN_002692d4(&frame.slot_44, gen_arru8_004fb348);
        object_ptr = GT_LOAD_P(void, item_ptr->voidptr_0);
        if (object_ptr == ((void *) 2))
        {
          FUN_00381eb8(&frame.slot_68, gen_str_004ab044, &frame.slot_88);
          FUN_002692d4(&frame.slot_64, &frame.slot_68);
          FUN_00257ad8(&frame.slot_44, frame.slot_64);
          FUN_002579ec(&frame.slot_64);
          aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_68) + (-0xc));
          if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_68), gen_arru32_00570fd0))
          {
            FUN_0038142c(aux_ptr, &frame.slot_8d);
          }
        }
        else
          if (object_ptr == ((void *) 3))
        {
          FUN_00381eb8(&frame.slot_70, gen_str_004ab050, &frame.slot_89);
          FUN_002692d4(&frame.slot_6c, &frame.slot_70);
          FUN_00257ad8(&frame.slot_44, frame.slot_6c);
          FUN_002579ec(&frame.slot_6c);
          aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_70) + (-0xc));
          if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_70), gen_arru32_00570fd0))
          {
            FUN_0038142c(aux_ptr, &frame.slot_8e);
          }
        }
        else
          if (object_ptr == ((void *) 1))
        {
          FUN_00381eb8(&frame.slot_60, gen_str_004ab03c, &frame.slot_87);
          FUN_002692d4(&frame.slot_5c, &frame.slot_60);
          FUN_00257ad8(&frame.slot_44, frame.slot_5c);
          FUN_002579ec(&frame.slot_5c);
          aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_60) + (-0xc));
          if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_60), gen_arru32_00570fd0))
          {
            FUN_0038142c(aux_ptr, &frame.slot_8c);
          }
        }
        else
        {
          FUN_00381eb8(&frame.slot_78, gen_str_004ab05c, &frame.slot_8a);
          FUN_002692d4(&frame.slot_74, &frame.slot_78);
          FUN_00257ad8(&frame.slot_44, frame.slot_74);
          FUN_002579ec(&frame.slot_74);
          aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_78) + (-0xc));
          if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_78), gen_arru32_00570fd0))
          {
            FUN_0038142c(aux_ptr, &frame.slot_8f);
          }
        }
        aux_ptr = FUN_00267be8(frame.slot_48, gen_arru8_004aafe0);
        if (aux_ptr != (&frame.slot_44))
        {
          FUN_00257ad8(aux_ptr, frame.slot_44);
        }
        aux_ptr = FUN_00267be8(frame.slot_48, gen_arru8_004ab004);
        FUN_0027f160(&frame.slot_7c, *((u32 *) (((void *) item_ptr) + 0x8)));
        if (aux_ptr != (&frame.slot_7c))
        {
          FUN_00257ad8(aux_ptr, frame.slot_7c);
        }
        FUN_002579ec(&frame.slot_7c);
        aux_ptr = FUN_00267be8(frame.slot_48, gen_str_004aaff4);
        FUN_0027f160(&frame.slot_80, *((u32 *) (((void *) item_ptr) + 0x4)));
        if (aux_ptr != (&frame.slot_80))
        {
          FUN_00257ad8(aux_ptr, frame.slot_80);
        }
        FUN_002579ec(&frame.slot_80);
        object_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_00247cf0_tmp, frame.slot_4c);
        if (GT_LOAD_P(LocalView_p2r8_b09_00_00247cf0_tmp, frame.slot_4c) == 0)
        {
          FUN_00257b7c(gen_str_004ab064);
        }
        thunk_FUN_6c6e_00272abc(frame.slot_84, frame.slot_48);
        temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_18);
        if (temp_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
        {
          fn_str_vector_m_insert_aux_b23f_0038603c(((void *) object_ptr) + 0x14, GT_LOAD_P(void, object_ptr->voidptr_18), frame.slot_84);
        }
        else
        {
          offset = 0;
          if (temp_ptr != 0)
          {
            thunk_FUN_00257a78(temp_ptr, frame.slot_84);
            offset = object_ptr->s32_18;
          }
          object_ptr->s32_18 = offset + 4;
        }
        FUN_002579ec(frame.slot_84);
        FUN_002579ec(&frame.slot_44);
        FUN_002579ec(frame.slot_48);
        delta = delta + 1;
        item_ptr = ((void *) item_ptr) + 0x40;
      }
      while (frame.slot_3c != delta);
      if (GT_LOAD_P(LocalView_p2r8_b09_00_00247cf0_ptr2, frame.slot_40) != 0)
      {
        thunk_FUN_00360654(GT_LOAD_P(LocalView_p2r8_b09_00_00247cf0_ptr2, frame.slot_40));
      }
      if (((void *) GT_LOAD_P(s32, frame.slot_38)) != (&frame.slot_4c))
      {
        FUN_b3b3_00257ad8(GT_LOAD_P(s32, frame.slot_38), GT_LOAD_P(LocalView_p2r8_b09_00_00247cf0_tmp, frame.slot_4c));
      }
      FUN_002579ec(&frame.slot_4c);
    }
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_50), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_50) + (-0xc), &frame.slot_90);
    }
  }
  return;
}
