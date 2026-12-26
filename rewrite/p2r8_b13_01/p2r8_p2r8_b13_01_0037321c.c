/* GT PSP EBOOT 0x0037321c - leaf helper */
#include "p2r8_b13_01.h"
LocalView_p2r8_b13_01_0037321c_tmp2 *p2r8_p2r8_b13_01_0037321c(u32 value, Arg1Object_cd63f9 *object2)
{
  u32 result;
  LocalView_p2r8_b13_01_0037321c_tmp2 *object_ptr;
  u32 state;
  LocalView_p2r8_b13_01_0037321c_ptr *item_ptr;
  LocalView_p2r8_b13_01_0037321c_ptr2 *node_ptr;
  LocalView_p2r8_b13_01_0037321c_ptr3 *record_ptr;
  gen_data_0056ecec = sceKernelCpuSuspendIntr_00476888();
  if (GT_LOAD_P(void, gen_ptr_0056ecf4) == 0)
  {
    label_1:
    object_ptr = 0;

  }
  else
  {
    record_ptr = GT_LOAD_P(void, gen_ptr_0056ecf4);
    if (value < (*((u32 *) GT_LOAD_P(void, gen_ptr_0056ecf4))))
    {
      for (record_ptr = (LocalView_p2r8_b13_01_0037321c_ptr3 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_0056ecf4))[5]); record_ptr != 0; record_ptr = GT_LOAD_P(void, record_ptr->voidptr_14))
      {
        if (record_ptr->u32_0 <= value)
          goto label_2;
      }

      goto label_1;
    }
    label_2:
    object_ptr = FUN_00372ac0(record_ptr, value);

    if (object_ptr != 0)
      goto label_3;
  }
  do
  {
    record_ptr = GT_LOAD_P(void, gen_ptr_0056ecf8);
    if (GT_LOAD_P(void, gen_ptr_0056ecf8) == 0)
      break;
    GT_STORE_P(gen_ptr_0056ecf8 , (u32 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_0056ecf8))[5]));
    object_ptr = FUN_00372ac0(record_ptr, value);
    node_ptr = (void *) gen_arru32_0056ecf4;
    item_ptr = GT_LOAD_P(void, gen_ptr_0056ecf4);
    if (GT_LOAD_P(void, gen_ptr_0056ecf4) != 0)
    {
      node_ptr = (void *) gen_arru32_0056ecf4;
      state = *((u32 *) GT_LOAD_P(void, gen_ptr_0056ecf4));
      while (record_ptr->u32_0 <= state)
      {
        node_ptr = (void *) (&item_ptr->ptr_14);
        item_ptr = GT_LOAD_P(LocalView_p2r8_b13_01_0037321c_ptr, item_ptr->ptr_14);
        if (item_ptr == 0)
        {
          record_ptr->u32_14 = 0;
          goto label_4;
        }
        state = item_ptr->u32_0;
      }

    }
    GT_STORE_P(record_ptr->ptr_14 , (void *) ((void *) item_ptr));
    label_4:
    GT_STORE_P(node_ptr->ptr_0 , record_ptr);

  }
  while (object_ptr == 0);
  label_3:
  sceKernelCpuResumeIntr_e041_004768a8(gen_data_0056ecec);

  if (object_ptr != 0)
  {
    object2->u32_0 = record_ptr->u32_4;
    object2->u32_4 = record_ptr->u32_8;
    state = (record_ptr->u32_10 & 0x7ff) >> 3;
    if ((record_ptr->u32_10 & 4) != 0)
    {
      state = FUN_77e4_00371f68((s32 *) (((u8 *) (&object_ptr->s32_4)) - object_ptr->s32_4));
    }
    result = FUN_00371edc(state & 0xff, record_ptr);
    FUN_9886_00371da0(state & 0xff, result, ((void *) object_ptr) + 8, ((void *) object2) + 8);
  }
  return object_ptr;
}
