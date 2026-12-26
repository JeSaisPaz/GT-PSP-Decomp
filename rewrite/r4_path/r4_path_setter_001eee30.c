/* GT PSP EBOOT 0x001eee30 - set a path field at offset 560. */
#include "r4_path.h"

void r4_path_setter_001eee30(void *self, void *path, void *a2, void *a3)
{
    r4path_path_setter_t(self, path, 0x00000230u, a2, a3);
}
