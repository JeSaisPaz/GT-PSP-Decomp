/* GT PSP EBOOT 0x00073b68 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_00073b68(u32 *object, u32 value2)
{
  Frame_00073b68 frame;
  void *aux_ptr;
  s8 *temp_ptr;
  s32 offset;
  u64 result;
  FUN_1eba_002b45f0(frame.slot_2c, value2);
  aux_ptr = FUN_002b456c(frame.slot_2c);
  GT_STORE_P(frame.slot_38 , 0);
  GT_STORE_P(frame.slot_34 , 0);
  GT_STORE_P(frame.slot_30 , 0);
  while (temp_ptr = FUN_002b456c(frame.slot_2c), (temp_ptr != 0) && ((*temp_ptr) != '\0'))
  {
    result = FUN_00373bf4(temp_ptr);
    frame.slot_3c = gt_fpu_bits(FUN_0036dec8((s32) result, (s32) (((u64) result) >> 0x20)));
    if (((void *) GT_LOAD_P(LocalView_p3_alclean_01_NestedView_00073b68_1, frame.slot_34)) == GT_LOAD_P(u32, frame.slot_30))
    {
      fn_str_vector_m_insert_aux_003965c4(&frame.slot_38, GT_LOAD_P(LocalView_p3_alclean_01_NestedView_00073b68_1, frame.slot_34), &frame.slot_3c);
    }
    else
    {
      if (GT_LOAD_P(LocalView_p3_alclean_01_NestedView_00073b68_1, frame.slot_34) != 0)
      {
        GT_LOAD_P(LocalView_p3_alclean_01_NestedView_00073b68_1, frame.slot_34)->u32_0 = frame.slot_3c;
      }
      GT_STORE_P(frame.slot_34 , (LocalView_p3_alclean_01_NestedView_00073b68_1 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_01_NestedView_00073b68_1, frame.slot_34)) + 4));
    }
  }

  if (1 < frame.slot_24)
  {
    offset = FUN_00066fa8(*object);
    FUN_00078ca8(offset + 4, (((u8 *) GT_LOAD_P(LocalView_p3_alclean_01_NestedView_00073b68_1, frame.slot_34)) - ((u8 *) GT_LOAD_P(void, frame.slot_38))) >> 2, GT_LOAD_P(void, frame.slot_38), aux_ptr);
  }
  FUN_00396574(GT_LOAD_P(void, frame.slot_38), GT_LOAD_P(LocalView_p3_alclean_01_NestedView_00073b68_1, frame.slot_34), frame.slot_3f);
  if (GT_LOAD_P(void, frame.slot_38) != 0)
  {
    FUN_af41_00331254(GT_LOAD_P(void, frame.slot_38));
  }
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_2c[0]), gen_arru8_00571298))
  {
    thunk_FUN_00331254(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_40);
  }
  return;
}
