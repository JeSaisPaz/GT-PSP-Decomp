/* GT PSP EBOOT 0x003107E0 - open an entry's data (offset in 0x40 units): from CONTENTS.DAT when an
 * install is valid (*generation > 0), else from GT.VOL at data_offset + offset. */
#include "gtvol.h"

s32 volume_open_data(GtVol *vol, u32 offset_units, s32 *generation)
{
    s32 fd;

    *generation = volume_install_generation(vol);
    if (*generation > 0) {
        fd = volume_open_at(vol, vol->install_path, offset_units * 0x40);
        if (fd >= 0)
            return fd;
    }
    return volume_open_at(vol, vol->vol_path, vol->data_offset + offset_units * 0x40);
}
