#!/bin/sh

source ../env.sh

../ib_write_bw --ib-dev mlx5_0 --output bandwidth ${SERVERIP}
