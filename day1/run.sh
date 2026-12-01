#!/usr/bin/env bash

if [ ! -f build/meson-private/coredata.dat ]; then
    meson setup build
fi

meson compile -C build
./build/day1
