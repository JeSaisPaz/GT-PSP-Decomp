/* GT PSP EBOOT 0x002d4bd0 - return 1 when the string contains a * or ? wildcard. */
#include "r6_scene.h"

u32 r6_scene_has_wildcard(const char *text)
{
    char c = text[0];

    if (c != 0) {
        do {
            text++;
            if (c == '*' || c == '?')
                return 1;
            c = text[0];
        } while (c != 0);
    }
    return 0;
}
