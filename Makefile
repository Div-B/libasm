NAME = libasm.a
CC = cc
CFLAGS = -Wall -Wextra -Werror -arch x86_64
# linux CFLAGS = -Wall -Wextra -Werror
ASM = nasm
#ASMFLAGS = -f elf64 linux
ASMFLAGS = -f macho64 #macos

SRCS = ft_strlen.s ft_strcpy.s ft_strcmp.s ft_write.s ft_read.s ft_strdup.s
OBJS = $(SRCS:.s=.o)
TEST		=	test

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.s
	$(ASM) $(ASMFLAGS) $< -o $@
test: $(NAME)
	$(CC) $(CFLAGS) main.c $(NAME) -o test

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) test

re: fclean all

.PHONY: all clean fclean re test