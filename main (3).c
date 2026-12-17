#include <stdio.h>

int main(void) {
    FILE *f1 = fopen("file1.txt", "r");
    FILE *f2 = fopen("file2.txt", "r");
    FILE *fout = fopen("output.txt", "w");

    if (f1 == NULL || f2 == NULL || fout == NULL) {
        printf("Помилка відкриття файлів.\n");
        if (f1) fclose(f1);
        if (f2) fclose(f2);
        if (fout) fclose(fout);
        return 1;
    }

    double a, b;
    int has_a = (fscanf(f1, "%lf", &a) == 1);
    int has_b = (fscanf(f2, "%lf", &b) == 1);

    /* Зливаємо обидва файли, поки в кожному є числа */
    while (has_a && has_b) {
        if (a <= b) {
            fprintf(fout, "%.6g ", a);
            has_a = (fscanf(f1, "%lf", &a) == 1);
        } else {
            fprintf(fout, "%.6g ", b);
            has_b = (fscanf(f2, "%lf", &b) == 1);
        }
    }

    /* Дописуємо залишок з першого файлу */
    while (has_a) {
        fprintf(fout, "%.6g ", a);
        has_a = (fscanf(f1, "%lf", &a) == 1);
    }

    /* Дописуємо залишок з другого файлу */
    while (has_b) {
        fprintf(fout, "%.6g ", b);
        has_b = (fscanf(f2, "%lf", &b) == 1);
    }

    fprintf(fout, "\n");

    fclose(f1);
    fclose(f2);
    fclose(fout);

    printf("Готово! Результат записано в output.txt.\n");
    return 0;
}