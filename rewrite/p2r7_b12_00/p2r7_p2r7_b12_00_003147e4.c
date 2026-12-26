/* GT PSP EBOOT 0x003147e4 - leaf helper */
#include "p2r7_b12_00.h"
void p2r7_p2r7_b12_00_003147e4(s32 value, s32 value2)
{
  u32 *aux_ptr;
  u8 *temp_ptr;
  u8 *call_ptr;
  LocalView_p2r7_b12_00_003147e4_ptr4 *object_ptr;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      call_ptr = (void *) gen_arru8_0055fc88;
      do
      {
        temp_ptr = call_ptr + 0x130;
        FUN_00309c34(call_ptr);
        call_ptr = temp_ptr;
      }
      while (temp_ptr != gen_arru8_00564888);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    call_ptr = (void *) gen_arru8_00564888;
    object_ptr = (void *) gen_arru32_00564758;
    aux_ptr = (u32 *) GT_LOAD_P(void, gen_ptr_00564758);
    while (1)
    {
      call_ptr = call_ptr + (-0x130);
      object_ptr = ((void *) object_ptr) + (-304);
      GT_LOAD_FN(Vcall_003147e4_1, GT_LOAD_P(Vtable_003147e4_ptr4, object_ptr->ptr_0)->ptr_0)(call_ptr);
      if (call_ptr == gen_arru8_0055fc88)
        break;
      (void) aux_ptr;
    }

  }
  return;
}
