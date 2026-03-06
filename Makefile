all: biaou.ino
	arduino-cli compile

run: all flash mon

flash:
	arduino-cli upload ./ -p /dev/ttyACM0

monitor:
	picocom -b 115200 /dev/ttyACM0

mon:
	arduino-cli monitor -p /dev/ttyACM0 --config 115200
