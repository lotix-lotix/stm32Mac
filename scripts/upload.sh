#!/bin/bash
OPENOCD="/opt/homebrew/bin/openocd"
FIRMWARE="$1"

echo "🚀 Starting upload via OpenOCD..."

$OPENOCD \
    -f interface/stlink.cfg \
    -f target/stm32f4x.cfg \
    -c "adapter speed 10" \
    -c "init" \
    -c "reset_config srst_only srst_nogate connect_assert_srst" \
    -c "reset halt" \
    -c "flash write_image erase \"$FIRMWARE\" 0x08000000" \
    -c "verify_image \"$FIRMWARE\" 0x08000000" \
    -c "reset run" \
    -c "exit"

EXIT_CODE=$?
if [ $EXIT_CODE -eq 0 ]; then
    echo "✅ Upload successful!"
else
    echo "❌ Upload failed with code $EXIT_CODE"
fi
exit $EXIT_CODE