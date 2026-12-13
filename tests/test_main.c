#include <stdio.h>
#include <stdlib.h>

void test_strlen(void);
void test_strcpy(void);
void test_strcmp(void);
void test_strdup(void);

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
    return EXIT_SUCCESS;
}