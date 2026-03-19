#!/bin/bash
set -e

PROJ_DIR=$(pwd)
ELF="./led.elf"
CHIP=stm32f0x
INTERFACE=stlink
TRANSPORT=hla_swd
USE_GDB=1

GDB=gdb-multiarch

usage() {
    echo "Usage: $0 [-p project_dir] [-e elf_file] [-c chip] [-i interface] [-t transport] [-g use GDB]"
    echo "Example: $0 -p . -e build/fw.elf -c stm32f4x -i stlink -t swd -g"
    exit 1
}

while getopts "p:e:c:i:t:gh?" opt; do
    case $opt in
        p) PROJ_DIR="$OPTARG" ;;
        e) ELF="$OPTARG" ;;
        c) CHIP="$OPTARG" ;;
        i) INTERFACE="$OPTARG" ;;
        t) TRANSPORT="$OPTARG" ;;
        g) USE_GDB="1" ;;
        h) usage ;;
        ?) usage ;;
        *) usage ;;
    esac
done

cd "$PROJ_DIR" || { echo "No such dir $PROJ_DIR"; exit 1; }

if [ -z "$ELF" ]; then
    ELF=$(find . -name "*.elf" | head -n1)
fi

echo "Project: $PROJ_DIR"
echo "ELF: $ELF"
echo "Chip: $CHIP"
echo "Interface: $INTERFACE"

openocd -f interface/${INTERFACE}.cfg \
        -c "transport select ${TRANSPORT}" \
        -f target/${CHIP}.cfg &
OPENOCD_PID=$!

cleanup() {
    echo "Killing OpenOCD"
    kill $OPENOCD_PID
}
trap cleanup EXIT INT TERM


if [ "$USE_GDB" = "1" ]; then
    until nc -z localhost 3333; do
        sleep 0.1
    done

    if [ -n "$ELF" ]; then
        $GDB "$ELF" \
            -ex "target extended-remote :3333" \
            -ex "monitor reset halt"
    else
        gdb -ex "target extended-remote :3333"
    fi
else
    echo "GDB disabled, OpenOCD running only"
    wait $OPENOCD_PID
fi
