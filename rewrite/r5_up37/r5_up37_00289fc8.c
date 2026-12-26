/* GT PSP EBOOT 0x00289fc8 - leaf helper */
#include "r5_up37.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up37_00289fc8(GenObj_up37_arg0_17d8a9 *source)
{
  s8 status;
  void *data_ptr;
  u8 *scan_ptr;
  GenObj_up37_00289fc8_tmp3 *node;
  u32 outcome;
  scan_ptr = GT_LOAD_P(void, source->f_48_ptr1) + (-4);
  status = GT_LOAD_P(GenObj_up37_00289fc8_tmp3, source->f_50)->f_20;
  GT_STORE_P(source->f_48 , scan_ptr);
  node = GT_LOAD_P(GenObj_up37_00289fc8_tmp3, source->f_50);
  if (node != 0)
  {
    callee_00427a70(node, node->f_8);
    callee_00360654(node);
    scan_ptr = GT_LOAD_P(void, source->f_48_ptr1);
  }
  if (((void *) GT_LOAD_P(void, source->f_44_ptr)) == scan_ptr)
  {
    GT_STORE_P(source->f_50 , 0);
  }
  else
  {
    GT_STORE_P(source->f_50_ptr1 , GT_LOAD_P(void, *((GT_PTR32(void) *) (scan_ptr + (-4)))));
    if (status != '\0')
    {
      outcome = GT_LOAD_P(GenObj_up37_00289fc8_tmp3, source->f_60)->f_8;
      data_ptr = callee_00287fe8(source);
      data_ptr = callee_00263de4(outcome, data_ptr);
      callee_00288628(source, data_ptr);
      return;
    }
  }
  callee_00288688(source);
  return;
}
