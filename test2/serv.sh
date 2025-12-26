#!/bin/sh

. ./env.sh

echo "Start data server"
../data_send --ib-dev mlx5_1 --size 524288 --duration 10 --port 18515 > /dev/null 2>&1 &

echo "Start hot data server"
../hot_trans --ib-dev mlx5_1 --size 524288 --port 18516 --output latency
