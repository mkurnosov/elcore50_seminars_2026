#!/bin/bash

ssh mkurnosov@192.168.41.31 "LD_PRELOAD=./hook.so ./ecl-example"

