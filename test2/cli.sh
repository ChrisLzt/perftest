#!/bin/sh

source ../env.sh

# echo "Start data client"
# ../data_send --ib-dev mlx5_0 --size 524288 --port 18515 --output latency ${SERVERIP}

echo "Start hot data client"
../hot_trans --ib-dev mlx5_0 --size 524288 --port 18516 --output latency ${SERVERIP}
