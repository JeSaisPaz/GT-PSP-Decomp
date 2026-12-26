/* GT PSP EBOOT 0x0023d3b0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023d3b0(GenObj_save_23_arg0_9b1d91 *value, u32 value2)
{
  void *handle;
  void *cursor;
  handle = GT_LOAD_P(void, value->f_18);
  if (handle == GT_LOAD_P(void, value->f_1c))
  {
    gen_callee_dad3a7_00416be0(((void *) value) + 0x14, handle, value2);
    return;
  }
  cursor = 0;
  if (handle != 0)
  {
    gen_callee_62914c_0023cc24(handle, gt_ptr_from_u32(value2));
    cursor = GT_LOAD_P(void, value->f_18);
  }
  GT_STORE_P(value->f_18_ptr1 , cursor + 4);
  return;
}
