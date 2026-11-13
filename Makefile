PORT = --upload-port /dev/serial/by-id/usb-STMicroelectronics_STM32_STLink_0672FF555185754867130940-if02

run:
	platformio run $(PORT)

