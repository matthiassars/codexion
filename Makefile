NAME        := codexion

SRC_DIR     := src
INC_DIR     := include
BUILD_DIR   := build

CC          := cc
CFLAGS      := -Wall -Wextra -Werror -pthread -I$(INC_DIR)
LDFLAGS     := -pthread

SRCS        := main.c \
               init_free.c \
               string_util.c \
               clock_util.c \
               threads.c \
               coder.c \
               queue.c \
               dongle.c \
               monitor.c \
               log.c

OBJS        := $(SRCS:%.c=$(BUILD_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

tsan: CFLAGS  += -fsanitize=thread
tsan: LDFLAGS += -fsanitize=thread
tsan: $(NAME)

clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all tsan clean fclean re
