#!/bin/sh

source ../env.sh

echo "Start mixed data client"
../hp_bench --ib-dev mlx5_0 --size 524288 --port 18515 ${SERVERIP}
