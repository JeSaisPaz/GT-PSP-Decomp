/* GT PSP EBOOT 0x00310724 - Memory Stick generation of a valid install, or -1.
 * Re-verifies the install whenever the stick generation changes (clearing the chunk bitmaps);
 * a stick status with any of bits 0x B0000 set means "no install". Holds state_lock. */
#include "gtvol.h"

s32 volume_install_generation(GtVol *vol)
{
    s32 generation;
    s32 ok;
    s32 result;

    gt_mutex_lock(&vol->state_lock);
    result = -1;
    if ((gt_ms_status() & 0xB0000) == 0) {
        generation = gt_ms_generation();
        if (generation != vol->install_generation) {
            vol->install_marker = -1;
            vol->install_generation = generation;
            vol->install_valid = 0;
            volume_clear_chunk_bitmaps(vol);
            if (generation > 0) {
                ok = volume_install_verify(vol);
                vol->install_valid = (u8)ok;
                if (ok != 0)
                    vol->install_marker = generation;
            }
        }
        result = vol->install_marker;
    } else {
        vol->install_marker = -1;
        vol->install_valid = 0;
        vol->install_generation = -1;
    }
    gt_mutex_unlock(&vol->state_lock);
    return result;
}
