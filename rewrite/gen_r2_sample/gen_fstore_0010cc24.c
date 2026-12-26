/* GT PSP EBOOT 0x0010cc24 - stores the f12 argument into EBOOT 0x004d989c (amt911 evidence). */
#include "gen_r2_sample.h"

void gen_fstore_0010cc24(float value)
{
    gen_fdata_004d989c = value;
    return;
}
