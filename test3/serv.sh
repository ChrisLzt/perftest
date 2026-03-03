#!/bin/sh

source ../env.sh

echo "Start mixed data server"
../hp_bench --ib-dev mlx5_0 --size 524288 --port 18515
