/* GT PSP EBOOT 0x0030DEA0 - [vslot 0x74] copy a node's path into dst if it fits (strlen < cap). */
#include "gtvol.h"

u32 volume_copy_node_path(GtVol *vol, GtFsNode *node, char *dst, u32 cap)
{
    GtString *str;
    const char *path;
    u32 fits;

    fits = 0;
    str = GT_LOAD_FN(GtFn_GtVolVtbl_node_path, GT_LOAD_P(const GtVolVtbl, vol->vtbl)->node_path)(vol, node, dst);
    path = gt_string_cstr(str);
    if (gt_strlen(path) < cap) {
        gt_strcpy(dst, path);
        fits = 1;
    }
    gt_string_release(str);
    return fits;
}
