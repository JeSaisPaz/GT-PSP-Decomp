/* GT PSP EBOOT 0x0030E84C - [vslot 0x9C] string handle of a node's path (relative to the mount point). */
#include "gtvol.h"

GtString *volume_node_path(GtVol *vol, GtFsNode *node)
{
    (void)vol;
    return GT_LOAD_P(GtString, node->path);
}
