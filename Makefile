NAME = libasm.a
CC = cc
ASM = nasm

OS := $(shell uname -s)

CFLAGS = -Wall -Wextra -Werror

ifeq ($(OS),Darwin)
    CFLAGS += -arch x86_64
    ASMFLAGS = -f macho64 -DPLATFORM_MACOS
else ifeq ($(OS),Linux)
    CFLAGS += -m64
    ASMFLAGS = -f elf64 -DPLATFORM_LINUX
else
    $(error Unsupported operating system: $(OS))
endif

SRCS = ft_strlen.s ft_strcpy.s ft_strcmp.s ft_write.s ft_read.s ft_strdup.s
OBJS = $(SRCS:.s=.o)
TEST		=	test
TEST_SRCS = tests/test_main.c tests/test_ft_strlen.c tests/test_ft_strcpy.c\
			tests/test_ft_strcmp.c tests/test_ft_strdup.c tests/test_ft_read.c\
			tests/test_ft_write.c
TEST_BIN = test_suite

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.s platform.inc
	$(ASM) $(ASMFLAGS)  $< -o $@
test: $(NAME)
	$(CC) $(CFLAGS) main.c $(NAME) -o test
check: $(NAME)
	$(CC) $(CFLAGS) $(TEST_SRCS) $(NAME) -o $(TEST_BIN)
	./$(TEST_BIN)
clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) test $(TEST_BIN)

re: fclean all

.PHONY: all clean fclean re test check