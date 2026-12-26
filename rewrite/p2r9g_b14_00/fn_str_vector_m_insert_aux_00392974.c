/* GT PSP EBOOT 0x00392974 - leaf helper */
#include "p2r9g_b14_00.h"
void fn_str_vector_m_insert_aux_00392974(Arg0Object_fbd878 *object, void *value2, void *value3)
{
  Frame_00392974 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u32 state;
  u32 word;
  void *aux_ptr;
  void *temp_ptr;
  u32 status;
  void *call_ptr;
  void *cursor;
  void *data_ptr = 0; /* original data_ptr is unwritten when the overflow path skips the allocation; 0 is the allowed deterministic choice. */
  aux_ptr = (void *) GT_LOAD_P(u8, object->ptr_4);
  if (aux_ptr != GT_LOAD_P(u8, object->ptr_8))
  {
    temp_ptr = 0;
    if (aux_ptr != 0)
    {
      FUN_e187_0039032c(aux_ptr, (void *) (((u8 *) aux_ptr) + (-4)));
      temp_ptr = (void *) GT_LOAD_P(u8, object->ptr_4);
    }
    GT_STORE_P(object->ptr_4 , (void *) (((u8 *) temp_ptr) + 4));
    FUN_422e_0039032c(frame.slot_2c, value3);
    aux_ptr = GT_LOAD_P(u8, object->ptr_4) + (-8);
    temp_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) aux_ptr) - ((u8 *) value2)) >> 2));
    if (temp_ptr != 0)
    {
      cursor = 0;
      call_ptr = GT_LOAD_P(u8, object->ptr_4) + (-8);
      do
      {
        aux_ptr = ((u8 *) aux_ptr) + (-4);
        cursor = cursor + 1;
        FUN_003917d8(call_ptr, aux_ptr);
        call_ptr = ((u8 *) call_ptr) + (-4);
      }
      while (temp_ptr != cursor);
    }
    FUN_b3b3_003917d8(value2, frame.slot_2c);
    if ((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) == gen_arru8_00571298)
    {
      return;
    }
    if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff) < 1)
    {
      thunk_FUN_182d_00331254(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_30);
      return;
    }
    return;
  }
  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  state = (((u8 *) aux_ptr) - ((u8 *) temp_ptr)) >> 2;
  if (state == 0x3fffffff)
  {
    FUN_1eba_00356ddc(gen_str_0049b840);
    state = 0x3fffffff;
  }
  status = 1;
  if (state == 0)
  {
    label_1:
    aux_ptr = (void *) ((__INTPTR_TYPE__) (status << 2));

    call_ptr = 0;
    if (status == 0)
      goto label_2;
  }
  else
  {
    status = state << 1;
    aux_ptr = (void *) ((__INTPTR_TYPE__) (-4));
    if (state <= status)
      goto label_1;
  }
  data_ptr = (void *) FUN_00331da0(aux_ptr);
  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  label_2:
  temp_ptr = (void *) FUN_00392910(temp_ptr, value2, data_ptr, &frame.slot_2d);

  if (temp_ptr != 0)
  {
    FUN_e187_0039032c(temp_ptr, value3);
  }
  temp_ptr = (void *) FUN_00392910(value2, GT_LOAD_P(u8, object->ptr_4), (void *) (((u8 *) temp_ptr) + 4), &frame.slot_2e);
  FUN_fixc9b04e_0039288c(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(u8, object->ptr_4), &frame.slot_2f);
  if (object->s32_0 != 0)
  {
    FUN_af41_00331254(*((u32 *) (((u8 *) object) + 0x0)));
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) data_ptr) + (u32) (__UINTPTR_TYPE__) aux_ptr))));
  GT_STORE_P(object->ptr_4 , (void *) temp_ptr);
  GT_STORE_P(object->ptr_0 , (void *) data_ptr);
  return;
}
