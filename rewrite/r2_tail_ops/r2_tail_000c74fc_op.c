/* GT PSP EBOOT 0x000c74fc - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC optimize ("O1")

float r2_tail_000c74fc_op(void)
{
  GenObj_t03_000c74fc_tmp *item;
  item = r2_fn_000c7360(0);
  return item->f_60c;
}
