#!/usr/bin/env bash
set -e

export PATH="/opt/cmake/bin:$PATH"
cd /home/birchstonereporting/Lease-File-Engine
source /home/birchstonereporting/Lease-File-Engine/venv/bin/activate
exec python3 /home/birchstonereporting/Lease-File-Engine/scripts/oversee_process.py