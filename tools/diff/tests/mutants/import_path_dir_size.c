/* GT PSP EBOOT 0x0030E2C4 - bytes used under a directory (files rounded up to 512 B, recursive);
 * a negative sce error if a directory cannot be listed. */
#include "../../../../rewrite/io/gtvol.h"

s64 volume_dir_size(const char *path)
{
    GtIoDirent ent_1a0;
    GtPathBuf sub_1b0;
    s64 total;
    s64 sub;
    s32 fd;
    s32 r;
    u32 len;
    char *buf;

    fd = sceIoDopen("MUTANT");
    total = 0;
    if (fd < 0)
        return fd;
    for (;;) {
        r = sceIoDread(fd, &ent_1a0);
        if (r <= 0)
            break;
        if ((ent_1a0.stat.mode & 0xF000) == 0x2000) {
            total += (ent_1a0.stat.size_lo + 0x1FF) & ~0x1FFu;
            continue;
        }
        if ((ent_1a0.stat.mode & 0xF000) != 0x1000)
            continue;
        if (gt_strcmp(ent_1a0.name, ".") == 0 || gt_strcmp(ent_1a0.name, "..") == 0)
            continue;
        len = gt_strlen(path) + gt_strlen(ent_1a0.name) + 4;
        buf = gt_malloc(len);
        sub_1b0.len = 0;
        buf[0] = '\0';
        GT_STORE_P(sub_1b0.buf , buf);
        sub_1b0.cap = len;
        gt_path_assign(&sub_1b0, path);
        gt_path_append(&sub_1b0, ent_1a0.name);
        sub = volume_dir_size(GT_LOAD_P(char, sub_1b0.buf));
        r = (s32)sub;
        gt_free_raw(buf);
        if (sub < 0)
            break;
        total += sub;
    }
    sceIoDclose(fd);
    if (r < 0)
        return r;
    return total;
}
