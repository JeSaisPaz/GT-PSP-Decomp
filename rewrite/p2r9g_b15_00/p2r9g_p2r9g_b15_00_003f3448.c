/* GT PSP EBOOT 0x003f3448 - leaf helper */
#include "p2r9g_b15_00.h"
void *p2r9g_p2r9g_b15_00_003f3448(Arg0Object_5c4f79 *value, s32 value2, Arg2Object_62d8de *value3, Arg3Object_ca5ef5 *object4)
{
  Frame_003f3448 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  u32 offset;
  void *data_ptr;
  
  u32 result;
  if ((value2 == 0) && ((result = 0, ((void *) value3) != (((void *) value) + 4))))
  {
    offset = *((u32 *) (GT_LOAD_P(u8, object4->ptr_0) + (-0xc)));
    frame.slot_30 = offset;
    data_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, value3->ptr_10) + (-0xc))));
    aux_ptr = (void *) frame.slot_2c;
    if (offset <= ((u32) ((__UINTPTR_TYPE__) data_ptr)))
    {
      aux_ptr = &frame.slot_30;
    }
    GT_STORE_P(((GT_PTR32(void) *) frame.slot_2c)[0], (void *) data_ptr);
    temp_ptr = gt_ptr_from_u32((u32) FUN_00332170(GT_LOAD_P(u8, object4->ptr_0), GT_LOAD_P(u8, value3->ptr_10), *aux_ptr));
    call_ptr = (void *) ((__INTPTR_TYPE__) (offset - ((s32) ((__INTPTR_TYPE__) data_ptr))));
    if (temp_ptr != 0)
    {
      call_ptr = temp_ptr;
    }
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) call_ptr)))
      goto label_1;
  }
  result = 1;
  label_1:
  call_ptr = (void *) FUN_00257c20(0x18, 4);

  if (((void *) (((u8 *) call_ptr) + 0x10)) != 0)
  {
    FUN_b3b3_00384f44((void *) (((u8 *) call_ptr) + 0x10), object4);
    thunk_FUN_00257a78((void *) (((u8 *) call_ptr) + 0x14), ((void *) object4) + 4);
  }
  FUN_7c5b_0035b2b8(result, call_ptr, value3, ((void *) value) + 4);
  value->s32_14 = value->s32_14 + 1;
  return call_ptr;
}
