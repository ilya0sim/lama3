#include <stdio.h>
#include <time.h>

#include "sort.h"
#include "stack.h"

int main(void)
{
    const int sizes[] = {5000, 10000, 25000, 50000, 75000};
    puts("n,insertion_ms,merge_ms");

    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++)
    {
        char filename[64];
        snprintf(filename, sizeof(filename), "test_data/data%d.txt", sizes[i]);

        FILE *file = fopen(filename, "r");
        if (file == NULL)
        {
            fprintf(stderr, "Не удалось открыть %s.\n", filename);
            return 1;
        }

        Node *insertion = NULL;
        Node *merge = NULL;
        int number;
        int count = 0;

        while (fscanf(file, "%d", &number) == 1)
        {
            push(&insertion, number);
            push(&merge, number);
            count++;
        }
        fclose(file);

        clock_t start = clock();
        insertion_sort(&insertion);
        double insertion_ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;

        start = clock();
        merge_sort(&merge);
        double merge_ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;

        printf("%d,%.6f,%.6f\n", count, insertion_ms, merge_ms);

        clear(&insertion);
        clear(&merge);
    }

    return 0;
}
