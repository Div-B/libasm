#include "../libasm.h"
#include <assert.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

static void test_write_normal(void)
{
    int fd[2];
    char buf[5];

    assert(pipe(fd) == 0);

    assert(ft_write(fd[1], "hello", 5) == 5);
    assert(close(fd[1]) == 0);

    assert(read(fd[0], buf, sizeof(buf)) == 5);
    assert(memcmp(buf, "hello", 5) == 0);

    assert(close(fd[0]) == 0);
}

static void test_write_partial_buffer(void)
{
    int fd[2];
    char buf[10];

    assert(pipe(fd) == 0);

    assert(ft_write(fd[1], "hello", 3) == 3);
    assert(close(fd[1]) == 0);

    assert(read(fd[0], buf, sizeof(buf)) == 3);
    assert(memcmp(buf, "hel", 3) == 0);

    assert(close(fd[0]) == 0);
}

static void test_write_zero_bytes(void)
{
    int fd[2];
    char buf[10];

    assert(pipe(fd) == 0);

    assert(ft_write(fd[1], "hello", 0) == 0);
    assert(close(fd[1]) == 0);

    assert(read(fd[0], buf, sizeof(buf)) == 0);

    assert(close(fd[0]) == 0);
}

static void test_write_binary(void)
{
    int fd[2];
    unsigned char src[] = {0x00, 0xFF, 0x80, 0x41};
    unsigned char buf[sizeof(src)];

    assert(pipe(fd) == 0);

    assert(ft_write(fd[1], src, sizeof(src))
           == (ssize_t)sizeof(src));

    assert(close(fd[1]) == 0);

    assert(read(fd[0], buf, sizeof(buf))
           == (ssize_t)sizeof(buf));

    assert(memcmp(buf, src, sizeof(src)) == 0);

    assert(close(fd[0]) == 0);
}

static void test_write_invalid_fd(void)
{
    errno = 0;

    assert(ft_write(-1, "hello", 5) == -1);
    assert(errno == EBADF);
}

static void test_write_read_only_fd(void)
{
    int fd[2];

    assert(pipe(fd) == 0);

    errno = 0;

    assert(ft_write(fd[0], "hello", 5) == -1);
    assert(errno == EBADF);

    assert(close(fd[0]) == 0);
    assert(close(fd[1]) == 0);
}

static void test_write_multiple_writes(void)
{
    int fd[2];
    char buf[6];

    assert(pipe(fd) == 0);

    assert(ft_write(fd[1], "abc", 3) == 3);
    assert(ft_write(fd[1], "def", 3) == 3);

    assert(close(fd[1]) == 0);

    assert(read(fd[0], buf, sizeof(buf)) == 6);
    assert(memcmp(buf, "abcdef", 6) == 0);

    assert(close(fd[0]) == 0);
}

static void test_write_broken_pipe(void)
{
    int fd[2];
    struct sigaction action = {0};
    struct sigaction old_action;

    action.sa_handler = SIG_IGN;
    assert(sigemptyset(&action.sa_mask) == 0);

    assert(sigaction(SIGPIPE, &action, &old_action) == 0);

    assert(pipe(fd) == 0);
    assert(close(fd[0]) == 0);

    errno = 0;

    assert(ft_write(fd[1], "hello", 5) == -1);
    assert(errno == EPIPE);

    assert(close(fd[1]) == 0);

    assert(sigaction(SIGPIPE, &old_action, NULL) == 0);
}

void test_write(void)
{
    test_write_normal();
    test_write_partial_buffer();
    test_write_zero_bytes();
    test_write_binary();
    test_write_invalid_fd();
    test_write_read_only_fd();
    test_write_multiple_writes();
    test_write_broken_pipe();
}