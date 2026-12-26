/* GT PSP EBOOT 0x002489a4 - leaf helper */
#include "p2r9g_b09_00.h"
void p2r9g_p2r9g_b09_00_002489a4(u32 *object, s32 value2, Arg2Object_34464f *object3)
{
  Frame_002489a4 frame;
  u32 result;
  s32 state;
  void *aux_ptr;
  s8 *temp_ptr;
  LocalView_p2r9g_b09_00_002489a4_ptr2 *object_ptr;
  u32 call_result;
  FUN_002c8ab4(frame.slot_2c);
  if (value2 == 1)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_002489a4_ptr2, object3->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab090);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(Vtable_002489a4_ptr2, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_002489a4_1, GT_LOAD_P(Vtable_002489a4_ptr2, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_002c88c0(frame.slot_2c, 0, result);
  }
  else
    if (1 < value2)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_002489a4_ptr2, object3->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab090);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(Vtable_002489a4_ptr2, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_002489a4_2, GT_LOAD_P(Vtable_002489a4_ptr2, object_ptr->ptr_0)->ptr_c)(&frame.slot_34, object_ptr);
    state = *((s32 *) (((u8 *) GT_LOAD_P(s8, frame.slot_34)) + (-0xc)));
    if (state < 1)
    {
      label_1:
      call_result = 0;

    }
    else
    {
      if ((*((s32 *) (((u8 *) GT_LOAD_P(s8, frame.slot_34)) + (-4)))) < 0)
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_P(s8, frame.slot_34)[0]);
      }
      else
      {
        FUN_00384ff8(&frame.slot_34);
        aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_P(s8, frame.slot_34)[0]);
      }
      call_result = 1;
      if (aux_ptr != ((void *) ((__INTPTR_TYPE__) 'N')))
        goto label_1;
    }
    if (1 < state)
    {
      if ((*((s32 *) (((u8 *) GT_LOAD_P(s8, frame.slot_34)) + (-4)))) < 0)
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_P(s8, frame.slot_34)[1]);
      }
      else
      {
        FUN_00384ff8(&frame.slot_34);
        aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_P(s8, frame.slot_34)[1]);
      }
      if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 'Y')))
      {
        call_result = call_result | 0x10;
      }
    }
    if (state < 3)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_002489a4_ptr2, object3->ptr_4);
    }
    else
    {
      if ((*((s32 *) (((u8 *) GT_LOAD_P(s8, frame.slot_34)) + (-4)))) < 0)
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_P(s8, frame.slot_34)[2]);
      }
      else
      {
        FUN_00384ff8(&frame.slot_34);
        aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_P(s8, frame.slot_34)[2]);
      }
      if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 'N')))
      {
        call_result = call_result | 0x100;
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_002489a4_ptr2, object3->ptr_4);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab090);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(Vtable_002489a4_ptr2, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_002489a4_2, GT_LOAD_P(Vtable_002489a4_ptr2, object_ptr->ptr_0)->ptr_c)(&frame.slot_30, object_ptr);
    FUN_002c88d8(frame.slot_2c, call_result, GT_LOAD_P(u8, frame.slot_30));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_30), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_30) + (-0xc), &frame.slot_3e);
    }
    if ((((void *) (((u8 *) GT_LOAD_P(s8, frame.slot_34)) + (-0xc))) != ((void *) gen_arrs8_00570fd0)) && ((state = FUN_0035c804((LocalView_p2r9g_b09_00_NestedView_002489a4_1 *) (((u8 *) GT_LOAD_P(s8, frame.slot_34)) + (-4)), 0xffffffff), state < 1)))
    {
      FUN_0038142c((LocalView_p2r9g_b09_00_NestedView_002489a4_1 *) (((u8 *) GT_LOAD_P(s8, frame.slot_34)) + (-0xc)), &frame.slot_3f);
    }
  }
  do
  {
    state = FUN_002c893c(frame.slot_2c);
    if (state != (-1))
      goto label_2;
    sceKernelDelayThread_0032a2b8(1000);
    state = FUN_00316844();
  }
  while (state == 0);
  FUN_002c8624(frame.slot_2c);
  label_2:
  state = FUN_002c893c(frame.slot_2c);

  if (state == 1)
  {
    temp_ptr = (void *) gen_tbl_004ab0f4;
    goto label_3;
  }
  if (state < 2)
  {
    if (state == 0)
    {
      temp_ptr = (void *) gen_str_004ab0ec;
      goto label_3;
    }
  }
  else
  {
    if (state == 2)
    {
      temp_ptr = (void *) gen_arrs8_004ab0f8;
      goto label_3;
    }
    if (state == 3)
    {
      temp_ptr = (void *) gen_str_004ab0dc;
      goto label_3;
    }
  }
  temp_ptr = (void *) gen_str_004ab0e4;
  label_3:
  FUN_6016_00381eb8(&frame.slot_3c, temp_ptr, &frame.slot_3d);

  FUN_002692d4(&frame.slot_38, &frame.slot_3c);
  if (object != (&frame.slot_38))
  {
    FUN_00257ad8(object, frame.slot_38);
  }
  FUN_002579ec(&frame.slot_38);
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_3c), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_40);
  }
  FUN_002c86bc(frame.slot_2c);
  return;
}
