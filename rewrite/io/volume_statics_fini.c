/* GT PSP EBOOT 0x0030E564 - .dtors entry: volume_statics(0, 0xFFFF). */
#include "gtvol.h"

void volume_statics_fini(void)
{
    volume_statics(0, 0xFFFF);
}
