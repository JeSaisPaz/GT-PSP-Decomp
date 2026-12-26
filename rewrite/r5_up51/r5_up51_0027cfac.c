/* GT PSP EBOOT 0x0027cfac - leaf helper */
#include "r5_up51.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up51_0027cfac(u32 value, GenObj_up51_arg1_156289 *value2)
{
  GenFrame_0027cfac frame;
  GenObj_up51_0027cfac_ptr *entry;
  u32 word;
  word = value2->f_20;
  entry = gen_callee_0c0786_0035e344(0x18);
  GT_STORE_P(entry->f_0 , gen_tbl_004cdf30);
  gen_callee_d4a319_00272aa0(((void *) entry) + 4);
  GT_STORE_P(entry->f_0 , gen_tbl_004d01c8);
  GT_STORE_P(frame.f_30[0] , value2);
  gen_callee_39bb40_00272aac(((void *) entry) + 8, frame.f_30);
  GT_STORE_P(entry->f_10_ptr2 , ((void *) value2) + 0x18);
  entry->f_14 = word;
  entry->f_c = word;
  gen_callee_a624d2_002811cc(value, entry);
  return value;
}
