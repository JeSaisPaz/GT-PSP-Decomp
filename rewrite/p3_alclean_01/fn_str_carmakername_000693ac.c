/* GT PSP EBOOT 0x000693ac - leaf helper */
#include "p3_alclean_01.h"
void fn_str_carmakername_000693ac(Arg0Object_8bd0b0 *value, s32 value2, void *value3)
{
  Frame_000693ac frame;
  LocalView_p3_alclean_01_000693ac_tmp *object_ptr;
  u32 result;
  u32 call_result;
  void *aux_ptr;
  u32 *temp_ptr;
  void *call_ptr;
  u64 out_value;
  u32 status_value;
  void *cursor;
  cursor = GT_LOAD_P(void, value->voidptr_4);
  call_ptr = cursor + 0x1c4;
  frame.slot_30[0] = value2;
  object_ptr = FUN_0038fab0(call_ptr, frame.slot_30);
  if (((cursor + 0x1c8) == object_ptr) || (frame.slot_30[0] < object_ptr->s32_10))
  {
    GT_STORE_P(frame.slot_14c , (void *) gen_arru8_005712a4);
    frame.slot_140 = frame.slot_30[0];
    FUN_0039032c(&frame.slot_13c, &frame.slot_14c);
    object_ptr = FUN_00390ed0(call_ptr, object_ptr, &frame.slot_140);
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_13c), gen_arru8_00571298))
    {
      thunk_FUN_00331254(GT_LOAD_P(u8, frame.slot_13c) + (-0xc), frame.slot_14f);
    }
    temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_14c) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_14c), gen_arru32_00571298))
    {
      thunk_FUN_00331254(temp_ptr, &frame.slot_150);
    }
  }
  result = FUN_00331f60(value3);
  fn_str_basic_string_assign_003905c4(((void *) object_ptr) + 0x14, value3, result);
  if (frame.slot_30[0] != 0)
  {
    return;
  }
  out_value = FUN_0012c170(value3);
  status_value = (u32) (((u64) out_value) >> 0x20);
  FUN_0012cebc((s32) out_value, status_value, &frame.slot_148, &frame.slot_144);
  if (frame.slot_144 < 0)
  {
    if (frame.slot_148 < 0)
    {
      FUN_0006844c(value, gen_str_0049b764, gen_arru8_0048513c);
      goto label_1;
    }
    call_result = FUN_00128880(frame.slot_148);
  }
  else
  {
    call_result = FUN_001288b8(frame.slot_144);
  }
  FUN_e741_0006844c(value, gen_str_0049b764, call_result);
  label_1:
  FUN_0012d1ec((s32) out_value, status_value, frame.slot_138, 0x100);

  FUN_0006844c(value, gen_str_0049b774, frame.slot_138);
  return;
}
