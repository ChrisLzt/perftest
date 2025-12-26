#!/bin/sh

. ./env.sh

../ib_send_lat --ib-dev mlx5_1 --output latency
