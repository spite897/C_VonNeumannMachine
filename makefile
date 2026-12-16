OBJECTS=cdisk.o cmemory.o
CFLAGS=-g -Wall -O3 `pkg-config --cflags glib-2.0` -DFULLVNM_REPORT_FLAG
LDLIBS=`pkg-config --libs glib-2.0`

$(P) : $(OBJECTS)

