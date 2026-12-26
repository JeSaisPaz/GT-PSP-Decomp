/* GT PSP EBOOT 0x00148CAC - clear the global word at 0x08CF2F08. */
#include "r3_batch.h"

void batch_00148cac_clear_global_f08(void)
{
    r3b_global_004eef08 = 0u;
}
