printf "%s " "Pico rebooting to BOOTSEL mode. Enter the name of the program to flash to continue."
read ans
picotool reboot -u -f
cmake -B build
cmake --build build --target "${ans}"
printf "%s " "Press any key to reboot into Application mode."
read ans
picotool reboot