/* GT PSP EBOOT 0x001eefd0 - set a path field at offset 576. */
#include "r4_path.h"

void r4_path_setter_001eefd0(void *self, void *path, void *a2, void *a3)
{
    r4path_path_setter_t(self, path, 0x00000240u, a2, a3);
}
