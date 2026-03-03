#!/bin/sh

source ../env.sh

# echo "Start data server"
# ../data_send --ib-dev mlx5_0 --size 524288 --port 18515 --output latency

echo "Start hot data server"
../hot_trans --ib-dev mlx5_0 --size 524288 --port 18516 --output latency
