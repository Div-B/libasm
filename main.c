#include "libasm.h"
#include <stdio.h>
#include <string.h>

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
    return 0;
}