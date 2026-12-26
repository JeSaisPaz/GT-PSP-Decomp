/* GT PSP EBOOT 0x001df200 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001df200(Arg0Object_eae7e9 *object, Arg1Object_9eba0d *object2)
{
  Frame_001df200 frame;
  s32 state;
  u32 *aux_ptr;
  u32 status;
  u32 mode;
  u32 *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  data_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_1a4);
  mode = *((u32 *) (((u8 *) data_ptr) + (-0xc)));
  frame.slot_28 = mode;
  status = *((u32 *) (((u8 *) call_ptr) + (-0xc)));
  aux_ptr = &frame.slot_24;
  if (mode <= status)
  {
    aux_ptr = &frame.slot_28;
  }
  frame.slot_24 = status;
  state = FUN_00332170(data_ptr, call_ptr, *aux_ptr);
  if (state == 0)
  {
    if (mode == status)
    {
      if ((*((s32 *) (((u8 *) call_ptr) + (-0xc)))) == 0)
      {
        return;
      }
      if (object->s32_20c != 0)
      {
        return;
      }
      call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) data_ptr) + (-0xc))));
    }
    else
    {
      call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) data_ptr) + (-0xc))));
    }
  }
  else
  {
    call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) data_ptr) + (-0xc))));
  }
  if (call_ptr == 0)
  {
    GT_STORE_P(frame.slot_2c , (void *) gen_arru8_00570fdc);
    FUN_003eaf60(&frame.slot_2c, &object->voidptr_1a4);
    temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_2c) + (-0xc));
    if (temp_ptr == gen_arru32_00570fd0)
    {
      call_ptr = (void *) GT_LOAD_P(Vtable_001df200_object, object->ptr_0);
    }
    else
    {
      call_ptr = (void *) FUN_f2d4_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff);
      if (((s32) ((__INTPTR_TYPE__) call_ptr)) < 1)
      {
        FUN_0038142c(temp_ptr, frame.slot_30);
        call_ptr = (void *) GT_LOAD_P(Vtable_001df200_object, object->ptr_0);
      }
      else
      {
        call_ptr = (void *) GT_LOAD_P(Vtable_001df200_object, object->ptr_0);
      }
    }
  }
  else
  {
    FUN_003815e0(&object->voidptr_1a4, object2);
    call_ptr = (void *) GT_LOAD_P(Vtable_001df200_object, object->ptr_0);
  }
  GT_LOAD_FN(Vcall_001df200_1, GT_LOAD_P(Vtable_001df200_object, object->ptr_0)->ptr_230)(object, 1);
  return;
}
