/* GT PSP EBOOT 0x0030E1BC - [vslot 0xA0] look up a node's path; returns the GtVolFileInfo by value
 * (C++ hidden result pointer `out`).  kind stays GT_FS_ENOENT when the path is not in the volume. */
#include "gtvol.h"

GtVolFileInfo *volume_stat_node(GtVolFileInfo *out, GtVol *vol, GtFsNode *node)
{
    GtString *str;

    str = GT_LOAD_P(GtString, node->path);
    gt_fs_stat_init(out);
    out->stat.kind = GT_FS_ENOENT;
    GT_LOAD_FN(GtFn_GtVolVtbl_find, GT_LOAD_P(const GtVolVtbl, vol->vtbl)->find)(vol, out, gt_string_cstr(str));
    gt_string_release(str);
    return out;
}
