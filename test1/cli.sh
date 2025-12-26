#!/bin/sh

. ./env.sh

#echo "${LD_LIBRARY_PATH}"
echo "SERVER:${SERVERIP}"

../ib_send_lat --ib-dev mlx5_1 --output latency ${SERVERIP}
