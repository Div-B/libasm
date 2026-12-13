#include "libasm.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int main(void)
{
    char *s = "hello";
    char dst1[100];
    char dst2[100];

    printf("real strlen: %zu\n", strlen(s));
    printf("ft_strlen:   %zu\n", ft_strlen(s));

    strcpy(dst1, "hello");
    ft_strcpy(dst2, "hello");

    printf("real strcpy: %s\n", dst1);
    printf("ft_strcpy:   %s\n", dst2);

    printf("return test: %p == %p\n", dst2, ft_strcpy(dst2, "abc"));


    printf("strcmp abc abc: %d\n", strcmp("abc", "abc"));
    printf("ft      abc abc: %d\n", ft_strcmp("abc", "abc"));

    printf("strcmp abc abd: %d\n", strcmp("abc", "abd"));
    printf("ft      abc abd: %d\n", ft_strcmp("abc", "abd"));

    printf("strcmp abd abc: %d\n", strcmp("abd", "abc"));
    printf("ft      abd abc: %d\n", ft_strcmp("abd", "abc"));

    printf("strcmp empty abc: %d\n", strcmp("", "abc"));
    printf("ft      empty abc: %d\n", ft_strcmp("", "abc"));


    ft_write(1, "Hello from ft_write\n", 20);

    errno = 0;
    ssize_t ret = ft_write(-1, "bad\n", 4);

    printf("ret: %zd\n", ret);
    printf("errno: %d\n", errno);
    perror("ft_write");


    char buf[100];
    int fd;

    fd = open("Makefile", O_RDONLY);
    if (fd == -1)
        return 1;

    ret = ft_read(fd, buf, sizeof(buf) - 1);
    if (ret < 0)
    {
        perror("ft_read:");
        close(fd);
        return EXIT_FAILURE;
    }

    buf[ret] = '\0';

    printf("read returned: %zd\n", ret);
    printf("buffer: [%s]\n", buf);

    close(fd);

    errno = 0;
    ret = ft_read(-1, buf, 20);

    printf("bad read ret: %zd\n", ret);
    printf("errno: %d\n", errno);
    perror("ft_read");

    char *s1;
    char *s2;

    s1 = strdup("hello");
    if( s1 == NULL)
    {
        perror("strdup");
        return EXIT_FAILURE;
    }
    s2 = ft_strdup("hello");
    if( s2 == NULL)
    {
        perror("ft_strdup");
        free(s1);
        return EXIT_FAILURE;
    }


    printf("real strdup: %s\n", s1);
    printf("ft_strdup:   %s\n", s2);

    printf("different pointers? %s\n", s1 != s2 ? "yes" : "no");

    free(s1);
    free(s2);

    return 0;
}