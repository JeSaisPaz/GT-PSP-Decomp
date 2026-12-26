#!/usr/bin/env bash
# Runs a command on one Vulkan driver: vulkan_env.sh dzn|lavapipe COMMAND...
#   dzn       the PC's graphics card under WSL (Mesa's Vulkan on Direct3D 12)
#   lavapipe  software
# DZN_ROOT is where mesa-vulkan-drivers is unpacked for dzn; dzn_local.json there names the library.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
soft=$root/work/vulkan/root/usr dzn=${DZN_ROOT:-$root/work/vulkan/dzn}
driver=$1
shift
case $driver in
dzn)
  export VK_DRIVER_FILES=$dzn/dzn_local.json MESA_D3D12_DEFAULT_ADAPTER_NAME=${MESA_D3D12_DEFAULT_ADAPTER_NAME:-NVIDIA}
  export LD_LIBRARY_PATH=$dzn/x/usr/lib/x86_64-linux-gnu:/usr/lib/wsl/lib:$soft/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
  ;;
lavapipe)
  export VK_DRIVER_FILES=$soft/share/vulkan/icd.d/lvp_icd.json
  export LD_LIBRARY_PATH=$soft/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
  ;;
*) echo "vulkan_env.sh: dzn or lavapipe, not $driver" >&2; exit 2 ;;
esac
exec "$@"
