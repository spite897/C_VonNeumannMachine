CFLAGS=-g -Wall -O3 `pkg-config --cflags glib-2.0` -DVNMACHINE_REPORT_EVERY_OPERATION
LDLIBS=`pkg-config --libs glib-2.0`

VNMachine_test: VNMachine.o
