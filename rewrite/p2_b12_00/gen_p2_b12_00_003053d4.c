/* GT PSP EBOOT 0x003053d4 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_003053d4(void)
{
  LocalView_p2_b12_00_003053d4_ptr *object_ptr;
  FUN_003304e0(gen_arru8_00543420);
  for (object_ptr = (LocalView_p2_b12_00_003053d4_ptr *) GT_LOAD_P(void, gen_ptr_00543418); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b12_00_003053d4_ptr, object_ptr->ptr_8))
  {
    GT_LOAD_FN(Vcall_003053d4_1, GT_LOAD_P(Vtable_003053d4_obj1, ((LocalView_p2_b12_00_003053d4_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0))->ptr_0)->ptr_8)(((LocalView_p2_b12_00_003053d4_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0)));
  }

  FUN_0033057c(gen_arru8_00543420);
  return;
}
