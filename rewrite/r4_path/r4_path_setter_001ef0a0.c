/* GT PSP EBOOT 0x001ef0a0 - set a path field at offset 584. */
#include "r4_path.h"

void r4_path_setter_001ef0a0(void *self, void *path, void *a2, void *a3)
{
    r4path_path_setter_t(self, path, 0x00000248u, a2, a3);
}
