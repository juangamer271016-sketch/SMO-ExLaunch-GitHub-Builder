#!/bin/sh
set -e
rm -rf build deploy && mkdir -p build deploy

FLAGS="-march=armv8-a+crc -mtune=cortex-a57 -fPIC -fvisibility=hidden -O2 \
-ffunction-sections -fdata-sections -fno-stack-protector -mno-outline-atomics \
-U_FORTIFY_SOURCE -D__SWITCH__ -D__RTLD_6XX__ \
-DEXL_LOAD_KIND=Module -DEXL_LOAD_KIND_ENUM=2 -DEXL_PROGRAM_ID=0x0100000000010000 \
-Isource -Isource/program -Isource/lib -Isource/nn -Isource/rtld"

for f in $(find source -name '*.cpp' -o -name '*.c' -o -name '*.s'); do
  o=build/$(echo "$f" | tr / _).o
  case "$f" in
    *.cpp)
      aarch64-linux-gnu-g++-14 $FLAGS -std=gnu++23 -fno-rtti -fno-exceptions \
      -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-threadsafe-statics \
      -c "$f" -o "$o"
      ;;
    *)
      aarch64-linux-gnu-gcc-14 $FLAGS -c "$f" -o "$o"
      ;;
  esac
done

aarch64-linux-gnu-ld -T misc/link.ld -shared --export-dynamic \
-z nodynamic-undefined-weak --gc-sections --build-id=sha1 \
-init=exl_module_init --exclude-libs=ALL -Bsymbolic \
build/*.o $(aarch64-linux-gnu-gcc-14 -print-libgcc-file-name) -o build/mod.elf

TOOLS=${TOOLS:-../switch-tools}
sed 's/0100801011c3e000/0100000000010000/' misc/npdm-json/application.json > build/npdm.json
$TOOLS/elf2nso build/mod.elf deploy/subsdk9
python3 mod_file/compiler/fix_npdm.py
$TOOLS/npdmtool build/npdm.json deploy/main.npdm
