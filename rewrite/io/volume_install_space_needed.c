/* GT PSP EBOOT 0x0030E6BC - [vslot 0xC8] Memory Stick bytes still needed for an install:
 * install size + 1 MiB, minus what volume_dir_size reports for ".../CONTENTS.DAT" (a file path,
 * so sceIoDopen fails and that term is 0 in practice). */
#include "gtvol.h"

s64 volume_install_space_needed(GtVol *vol, u32 value2, u32 value3)
{
  (void) value2;
    GtPathBuf path_a0;
    char text_94[0x80];
    u64 need;
    s64 have;

    need = GT_LOAD_FN(GtFn_GtVolVtbl_install_size, GT_LOAD_P(const GtVolVtbl, vol->vtbl)->install_size)(vol, gt_ptr_from_u32(value2), value3) + 0x100000;
    GT_STORE_P(path_a0.buf , text_94);
    path_a0.cap = sizeof text_94;
    path_a0.len = 0;
    text_94[0] = '\0';
    gt_path_append(volume_install_dir(&path_a0), "CONTENTS.DAT");
    have = volume_dir_size(GT_LOAD_P(char, path_a0.buf));
    if (have < 0)
        have = 0;
    if ((u64)have < need)
        return need - have;
    return 0;
}
