/* GT PSP EBOOT 0x00213a28 - leaf helper */
#include "p2r9s_b08_00.h"
void p2r9s_p2r9s_b08_00_00213a28(s32 value)
{
  LocalView_p2r9s_b08_00_00213a28_ptr *object_ptr;
  s32 *aux_ptr;
  s32 state;
  void *temp_ptr;
  FUN_003304e0(gen_arru8_004f2250);
  if (gen_data_004f2248 == ((u32) value))
  {
    if (GT_LOAD_P(void, gen_ptr_004f2240) != 0)
    {
      GT_LOAD_FN(Vcall_00213a28_1, GT_LOAD_P(Vtable_00213a28_gen_ptr_004f2240, ((LocalView_p2r9s_b08_00_00213a28_gen_ptr_004f2240 *) GT_LOAD_P(void, gen_ptr_004f2240))->ptr_0)->ptr_c)(GT_LOAD_P(void, gen_ptr_004f2240), 1);
    }
  }
  else
  {
    object_ptr = (void *) FUN_00213698();
    if (GT_LOAD_P(LocalView_p2r9s_b08_00_00213a28_ptr, object_ptr->ptr_0) != object_ptr)
    {
      object_ptr = (void *) FUN_91c7_00213698(gen_arru8_004f2250);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b08_00_00213a28_ptr, object_ptr->ptr_0);
      aux_ptr = (void *) FUN_00213698();
      if (((void *) object_ptr) != aux_ptr)
      {
        state = object_ptr->s32_c;
        while (value != state)
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b08_00_00213a28_ptr, object_ptr->ptr_0);
          if (((void *) aux_ptr) == object_ptr)
            goto label_1;
          state = object_ptr->s32_c;
        }

        temp_ptr = (void *) FUN_00213698();
        FUN_00414ddc(temp_ptr, object_ptr);
      }
    }
  }
  label_1:
  FUN_73c9_0033057c(gen_arru8_004f2250);

  return;
}
