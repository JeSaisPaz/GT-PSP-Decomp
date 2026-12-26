/* GT PSP EBOOT 0x003071d8 - add in host byte order and write back big-endian. */
#include "r6_scene.h"

void r6_scene_bswap_add(R6SceneBswap *self, u32 value)
{
    u32 word = self->word;
    u32 host = (word << 24) | ((word >> 8) & 0xffu) << 16 |
               ((word >> 16) & 0xffu) << 8 | (word >> 24);
    u32 sum = host + value;

    if (host != 0)
        self->word = (sum << 24) | ((sum >> 8) & 0xffu) << 16 |
                     ((sum >> 16) & 0xffu) << 8 | (sum >> 24);
}
