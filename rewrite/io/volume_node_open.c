/* GT PSP EBOOT 0x0030E854 - [vslot 0x48] resolve a node for opening: files succeed (1) with
 * node->stat and node->offset_units filled; directories fail with GT_FS_EISDIR, missing paths
 * with the lookup's error (GT_FS_ENOENT). */
#include "gtvol.h"

u32 volume_node_open(GtVol *vol, GtFsNode *node)
{
    /* sole local: result must land at entry_sp-0x50 like the original, since stat_node leaves
     * stat.field_0c untouched and it is copied into node->stat */
    GtVolFileInfo result;

    if (node->special != 0)
        return gt_fs_node_no_entry(vol, node);
    GT_LOAD_FN(GtFn_GtVolVtbl_stat_node, GT_LOAD_P(const GtVolVtbl, vol->vtbl)->stat_node)(&result, vol, node);
    if (result.stat.kind != GT_FS_OK) {
        node->stat.kind = result.stat.kind;
        return 0;
    }
    if (result.stat.type != GT_VOL_FILE && result.stat.type != GT_VOL_FILE_PACKED) {
        node->stat.kind = GT_FS_EISDIR;
        return 0;
    }
    node->stat = result.stat;
    node->offset_units = result.offset_units;
    return 1;
}
