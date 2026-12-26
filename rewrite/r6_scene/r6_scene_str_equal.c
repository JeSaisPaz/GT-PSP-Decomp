/* GT PSP EBOOT 0x002d4a84 - return 1 only when both strings end together. */
#include "r6_scene.h"

u32 r6_scene_str_equal(const char *a, const char *b)
{
    char ca = a[0];
    char cb = b[0];

    if (ca != 0 && cb != 0 && ca == cb) {
        do {
            a++;
            ca = a[0];
            b++;
            cb = b[0];
            if (ca == 0 || cb == 0)
                break;
        } while (ca == cb);
    }
    if (ca == 0)
        return (cb == 0) ? 1u : 0u;
    return 0;
}
