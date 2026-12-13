#include "../libasm.h"
#include <assert.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>

static void test_read_normal(void)
{
    int fd[2];
    char buf[10];

    assert(pipe(fd) == 0);
    assert(write(fd[1], "hello", 5) == 5);
    assert(close(fd[1]) == 0);

    assert(ft_read(fd[0], buf, 5) == 5);
    assert(memcmp(buf, "hello", 5) == 0);

    assert(close(fd[0]) == 0);
}

static void test_read_partial(void)
{
    int fd[2];
    char buf[10];

    memset(buf, 'X', sizeof(buf));

    assert(pipe(fd) == 0);
    assert(write(fd[1], "abc", 3) == 3);
    assert(close(fd[1]) == 0);

    assert(ft_read(fd[0], buf, sizeof(buf)) == 3);
    assert(memcmp(buf, "abc", 3) == 0);

    for (size_t i = 3; i < sizeof(buf); i++)
        assert(buf[i] == 'X');

    assert(close(fd[0]) == 0);
}

static void test_read_eof(void)
{
    int fd[2];
    char buf[10];

    memset(buf, 'X', sizeof(buf));

    assert(pipe(fd) == 0);
    assert(close(fd[1]) == 0);

    assert(ft_read(fd[0], buf, sizeof(buf)) == 0);

    for (size_t i = 0; i < sizeof(buf); i++)
        assert(buf[i] == 'X');

    assert(close(fd[0]) == 0);
}

static void test_read_zero_bytes(void)
{
    int fd[2];
    char buf[10];

    memset(buf, 'X', sizeof(buf));

    assert(pipe(fd) == 0);
    assert(write(fd[1], "abc", 3) == 3);
    assert(close(fd[1]) == 0);

    assert(ft_read(fd[0], buf, 0) == 0);
    assert(buf[0] == 'X');

    assert(ft_read(fd[0], buf, 3) == 3);
    assert(memcmp(buf, "abc", 3) == 0);

    assert(close(fd[0]) == 0);
}

static void test_read_binary(void)
{
    int fd[2];
    unsigned char src[] = {0x00, 0xFF, 0x80, 0x41};
    unsigned char buf[sizeof(src)];

    assert(pipe(fd) == 0);

    assert(write(fd[1], src, sizeof(src))
           == (ssize_t)sizeof(src));

    assert(close(fd[1]) == 0);

    assert(ft_read(fd[0], buf, sizeof(buf))
           == (ssize_t)sizeof(buf));

    assert(memcmp(buf, src, sizeof(src)) == 0);

    assert(close(fd[0]) == 0);
}

static void test_read_invalid_fd(void)
{
    char buf[10];

    errno = 0;

    assert(ft_read(-1, buf, sizeof(buf)) == -1);
    assert(errno == EBADF);
}

static void test_read_write_only_fd(void)
{
    int fd[2];
    char buf[10];

    assert(pipe(fd) == 0);

    errno = 0;

    assert(ft_read(fd[1], buf, sizeof(buf)) == -1);
    assert(errno == EBADF);

    assert(close(fd[0]) == 0);
    assert(close(fd[1]) == 0);
}

static void test_read_nonblocking(void)
{
    int fd[2];
    int flags;
    char buf[10];
    int saved_errno;

    assert(pipe(fd) == 0);

    flags = fcntl(fd[0], F_GETFL);
    assert(flags != -1);

    assert(fcntl(fd[0], F_SETFL,
                 flags | O_NONBLOCK) != -1);

    errno = 0;

    assert(ft_read(fd[0], buf, sizeof(buf)) == -1);

    saved_errno = errno;

    assert(saved_errno == EAGAIN ||
           saved_errno == EWOULDBLOCK);

    assert(close(fd[0]) == 0);
    assert(close(fd[1]) == 0);
}

static void test_read_multiple_reads(void)
{
    int fd[2];
    char buf[3];

    assert(pipe(fd) == 0);
    assert(write(fd[1], "abcdef", 6) == 6);
    assert(close(fd[1]) == 0);

    assert(ft_read(fd[0], buf, 3) == 3);
    assert(memcmp(buf, "abc", 3) == 0);

    assert(ft_read(fd[0], buf, 3) == 3);
    assert(memcmp(buf, "def", 3) == 0);

    assert(ft_read(fd[0], buf, 3) == 0);

    assert(close(fd[0]) == 0);
}

void test_read(void)
{
    test_read_normal();
    test_read_partial();
    test_read_eof();
    test_read_zero_bytes();
    test_read_binary();
    test_read_invalid_fd();
    test_read_write_only_fd();
    test_read_nonblocking();
    test_read_multiple_reads();
}