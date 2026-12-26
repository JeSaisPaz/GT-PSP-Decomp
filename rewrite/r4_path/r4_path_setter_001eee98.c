/* GT PSP EBOOT 0x001eee98 - set a path field at offset 564. */
#include "r4_path.h"

void r4_path_setter_001eee98(void *self, void *path, void *a2, void *a3)
{
    r4path_path_setter_t(self, path, 0x00000234u, a2, a3);
}
