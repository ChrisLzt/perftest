#!/bin/sh

. ./env.sh

echo "Start data client"
../data_send --ib-dev mlx5_1 --size 524288 --duration 10 --port 18515  ${SERVERIP} > /dev/null 2>&1 &

echo "Start hot data client"
../hot_trans --ib-dev mlx5_1 --size 524288 --port 18516 --output latency  ${SERVERIP}
