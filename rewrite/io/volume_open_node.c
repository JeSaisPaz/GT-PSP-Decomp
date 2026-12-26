/* GT PSP EBOOT 0x0030F278 - [vslot 0x2C] create (or reuse) a node for `path` on this volume; the node
 * keeps the path with the mount point stripped, which is what volume_find receives. */
#include "gtvol.h"

GtFsNode *volume_open_node(GtVol *vol, const char *path, GtFsNode *node)
{
    GtPathBuf rel_30;
    u32 len;
    GtString *str;
    /* Match the original's 0x30-byte frame: 0x309f38 copies its uninitialised stat field. */
    volatile u32 pad[2] __attribute__((unused));

    pad[0] = (vol != 0);
    pad[1] = 0;

    if (node == 0) {
        node = gt_node_new();
        if (node == 0)
            return 0;
    } else {
        gt_node_addref(node);
    }
    GT_STORE_P(node->fs , vol);
    len = gt_strlen(path);
    str = gt_string_alloc(len + 2);
    gt_node_set_path(node, str);
    GT_STORE_P(rel_30.buf , gt_string_cstr(str));
    rel_30.len = 0;
    GT_LOAD_P(char, rel_30.buf)[0] = '\0';
    rel_30.cap = len + 2;
    gt_path_assign(&rel_30, gt_path_strip_mount(GT_LOAD_P(const char, vol->mount_name), path));
    gt_string_release(str);
    gt_fs_bind_node(vol, node);
    return node;
}
