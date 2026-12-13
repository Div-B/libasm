#include <stdio.h>
#include <stdlib.h>

void test_strlen(void);
void test_strcpy(void);
void test_strcmp(void);
void test_strdup(void);
void test_read(void);
void test_write(void);

int main(void)
{
    printf("Running ft_strlen tests...\n");

    test_strlen();

    printf("All ft_strlen tests passed.\n");

    printf("Running ft_strcpy tests...\n");
    test_strcpy();
    printf("All ft_strcpy tests passed.\n");

    printf("Running ft_strcmp tests...\n");
    test_strcmp();
    printf("All ft_strcmp tests passed.\n");

    printf("Running ft_strdup tests...\n");
    test_strdup();
    printf("All ft_strdup tests passed.\n");

    printf("Running ft_read tests...\n");
    test_read();
    printf("All ft_read tests passed.\n");

    printf("Running ft_write tests...\n");
    test_write();
    printf("All ft_write tests passed.\n");

    printf("\nAll six function test suites passed.\n");
    return EXIT_SUCCESS;
}