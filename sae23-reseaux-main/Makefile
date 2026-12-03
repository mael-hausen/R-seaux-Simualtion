CC = gcc
CFLAGS = -Wall -Wextra -g

SRCS = utils.c equipements.c reseau.c trame.c commutation.c stp.c main.c
OBJS = $(SRCS:.c=.o)
EXEC = main

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(EXEC)
