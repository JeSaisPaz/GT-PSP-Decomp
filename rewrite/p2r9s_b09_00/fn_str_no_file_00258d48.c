/* GT PSP EBOOT 0x00258d48 - leaf helper */
#include "p2r9s_b09_00.h"
void *fn_str_no_file_00258d48(void *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 *object6)
{
  Frame_00258d48 frame;
  LocalView_p2r9s_b09_00_00258d48_tmp *object_ptr;
  LocalView_p2r9s_b09_00_00258d48_ptr *item_ptr;
  s8 *aux_ptr;
  u32 result;
  s32 state;
  (void) value2;
  (void) value3;
  (void) value4;
  (void) value5;
  FUN_00381eb8(&frame.slot_bc, gen_arru8_0048aa6c, frame.slot_bf);
  FUN_002675e0(&frame.slot_b8, &frame.slot_bc);
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_bc), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_bc) + (-0xc), &frame.slot_c0);
  }
  FUN_002650e4(frame.slot_b4, &frame.slot_b8);
  FUN_00272764(frame.slot_b0, frame.slot_b4);
  item_ptr = (void *) FUN_00258b28();
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b09_00_00258d48_tmp, item_ptr->ptr_0);
  result = 0;
  if (object_ptr != 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_14);
    if (aux_ptr == 0)
    {
      aux_ptr = (void *) gen_str_004abfc4;
    }
    FUN_00378830(frame.slot_a4, aux_ptr, 0x80);
    frame.slot_25 = 0;
    result = object_ptr->u32_18;
  }
  FUN_002727ec(frame.slot_b0, gen_str_004abfd0, *object6, frame.slot_a4, result);
  if (object_ptr != 0)
  {
    FUN_0025e908(object_ptr, frame.slot_b0);
  }
  FUN_00384f44(value, frame.slot_b8 + 0x1c);
  FUN_002579ec(frame.slot_a8);
  FUN_002579ec(frame.slot_b4);
  FUN_4202_002579ec(&frame.slot_b8);
  return value;
}
