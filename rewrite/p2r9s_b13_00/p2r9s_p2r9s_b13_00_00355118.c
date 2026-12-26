/* GT PSP EBOOT 0x00355118 - leaf helper */
#include "p2r9s_b13_00.h"
void p2r9s_p2r9s_b13_00_00355118(Arg0Object_1773ad *value, u32 value2)
{
  Vtable_00355118_ptr *object_ptr;
  Vcall_00355118_1 handler;
  u32 offset;
  u32 state;
  GT_PTR32(u8) *aux_ptr;
  state = value->u32_6c & value2;
  if (state != 0)
  {
    value->u32_6c = value->u32_6c & (~value2);
    aux_ptr = (void *) gen_tbl_004dce54;
    do
    {
      offset = GenClz((u32) ((__UINTPTR_TYPE__) state));
      object_ptr = (void *) (((u8 *) aux_ptr) + ((s32) (((-1) - offset) * 4)));
      state = (state << (offset & 0x1f)) << 1;
      aux_ptr = (GT_PTR32(u8) *) (((u8 *) aux_ptr) + ((s32) (((-1) - offset) * 4)));
      handler = GT_LOAD_FN(Vcall_00355118_1, object_ptr->ptr_0);
      handler(value, (void *) handler);
    }
    while (state != 0);
  }
  return;
}
