/* GT PSP EBOOT 0x00296a30 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_00296a30(u32 value, u32 value2, s32 value3, void *value4)
{
  Frame_00296a30 frame;
  void *aux_ptr;
  s32 offset;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_1eba_00294674(frame.slot_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(LocalView_p3_alclean_04_NestedView_00296a30_1, frame.slot_20[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ae3cc);
    }
    aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_04_NestedView_00296a30_1, frame.slot_20[0])->voidptr_18);
    if (aux_ptr == GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_04_NestedView_00296a30_1, frame.slot_20[0])->voidptr_1c))
    {
      fn_str_vector_m_insert_aux_0038603c((LocalView_p3_alclean_04_NestedView_00296a30_1 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_04_NestedView_00296a30_1, frame.slot_20[0])) + 0x14), aux_ptr, value4);
    }
    else
    {
      offset = 0;
      if (aux_ptr != 0)
      {
        thunk_FUN_e187_00272abc(aux_ptr, value4);
        offset = GT_LOAD_P(LocalView_p3_alclean_04_NestedView_00296a30_1, frame.slot_20[0])->s32_18;
      }
      GT_LOAD_P(LocalView_p3_alclean_04_NestedView_00296a30_1, frame.slot_20[0])->s32_18 = offset + 4;
    }
    FUN_002579ec(frame.slot_20);
  }
  return;
}
