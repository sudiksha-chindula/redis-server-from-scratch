CC = gcc
CFLAGS = -O3 -Wall
LDFLAGS = -lpthread

SRCS = server.c client.c parser.c store.c persistence.c
OBJS = $(SRCS:.c=.o)
EXEC = redis-lite

$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $(EXEC) $(LDFLAGS)

clean:
	rm -f $(OBJS) $(EXEC)
