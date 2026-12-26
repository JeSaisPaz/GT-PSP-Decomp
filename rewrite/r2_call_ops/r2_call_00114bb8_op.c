/* GT PSP EBOOT 0x00114bb8 - adapted operation */
#include "r2_call_ops.h"

void r2_call_00114bb8_op(R2ClearHost *host)
{
  r2_fn_00122384(&host->slot_20c, 0.0f);
  r2_fn_00122384(&host->slot_268, 0.0f);
  r2_fn_00122384(&host->slot_2c4, 0.0f);
  r2_fn_00122384(&host->slot_2f0, 0.0f);
  r2_fn_00122384(&host->slot_31c, 0.0f);
  r2_fn_00122384(&host->slot_348, 0.0f);
  r2_fn_00122384(&host->slot_374, 0.0f);
  r2_fn_00122384(&host->slot_3a0, 0.0f);
  return;
}
