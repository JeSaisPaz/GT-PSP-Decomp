/* GT PSP EBOOT 0x0017b1d8 - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_0017b1d8(Arg0Object_d5090f *value, Arg1Object_8371eb *object2)
{
  Frame_0017b1d8 frame;
  u32 result;
  void *aux_ptr;
  void *temp_ptr;
  u32 offset;
  u32 *call_ptr;
  u32 *data_ptr;
  LocalView_p2r9g_b05_00_0017b1d8_tmp5 *object_ptr;
  void *work_ptr;
  void *state_ptr;
  FUN_003304e0(gen_arru8_004f0100);
  FUN_422e_00384f44(&frame.slot_38, (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b1d8_tmp5, value->ptr_1e4)) + 8));
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b1d8_tmp5, object2->ptr_0);
  if ((*((s32 *) (((void *) object_ptr) + (-12)))) == 0)
  {
    GT_STORE_P(frame.slot_3c , (void *) gen_arru8_00570fdc);
    FUN_003eaf60(&frame.slot_3c, (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b1d8_tmp5, value->ptr_1e4)) + 8));
    data_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b1d8_tmp5, frame.slot_3c)) + (-0xc));
    if (data_ptr == gen_arru32_00570fd0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b1d8_tmp5, value->ptr_1e4);
    }
    else
    {
      if (gt_gen_xadd_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b1d8_tmp5, frame.slot_3c)) + (-4), 0xffffffff) < 1)
      {
        FUN_0038142c(data_ptr, frame.slot_3f);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b1d8_tmp5, value->ptr_1e4);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b1d8_tmp5, value->ptr_1e4);
      }
    }
  }
  else
  {
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b1d8_tmp5, value->ptr_1e4);
    result = FUN_00331f60(object_ptr);
    fn_str_ill_insert_003864c0((void *) (((u8 *) aux_ptr) + 8), object_ptr, result);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b1d8_tmp5, value->ptr_1e4);
  }
  offset = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_8) + (-0xc)));
  frame.slot_34 = offset;
  temp_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_38) + (-0xc))));
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) temp_ptr);
  call_ptr = (void *) frame.slot_30;
  if (offset <= ((u32) ((__UINTPTR_TYPE__) temp_ptr)))
  {
    call_ptr = &frame.slot_34;
  }
  state_ptr = (void *) FUN_00332170(GT_LOAD_P(u8, object_ptr->ptr_8), GT_LOAD_P(u8, frame.slot_38), *call_ptr);
  object_ptr = (LocalView_p2r9g_b05_00_0017b1d8_tmp5 *) ((__INTPTR_TYPE__) (offset - ((s32) ((__INTPTR_TYPE__) temp_ptr))));
  if (state_ptr != 0)
  {
    object_ptr = state_ptr;
  }
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_38), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_38) + (-0xc), &frame.slot_40);
  }
  FUN_0033057c(gen_arru8_004f0100);
  if (object_ptr != 0)
  {
    FUN_0017a2e0(value);
  }
  return;
}
