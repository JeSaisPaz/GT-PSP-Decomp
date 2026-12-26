/* GT PSP EBOOT 0x001eedc8 - set a path field at offset 556. */
#include "r4_path.h"

void r4_path_setter_001eedc8(void *self, void *path, void *a2, void *a3)
{
    r4path_path_setter_t(self, path, 0x0000022cu, a2, a3);
}
