CC=gcc

CFLAGS=-Iconfig \
       -Ikernel/include \
       -Iportable/include \
       -Iportable/Posix \
       -pthread

SRC=app/main.c \
    kernel/tasks.c \
    kernel/queue.c \
    kernel/list.c \
    kernel/timers.c \
    kernel/event_groups.c \
    kernel/stream_buffer.c \
    portable/Posix/port.c \
    portable/Posix/utils/wait_for_event.c\
	kernel/portable/MemMang/heap_4.c

all:
	$(CC) $(SRC) $(CFLAGS) -o freertos_posix
