#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

#define COUNT 3
#define NAME_LEN 30
#define FILENAME "routes.txt"

struct Busroute {
    int number;
    char startroad[NAME_LEN];
    char stoproad[NAME_LEN];
    double length;
    int stopcount;
};

struct Busroute input_route(int number);
double calculate_distance(double length, int stopcount);
void print_route(struct Busroute r, int number);
int print_short_route(struct Busroute r, int number, double threshold);
int writefile(const char *fname, const char *mode, const struct Busroute routes[], int size);

int main(void) {
    struct Busroute routes[COUNT];
    double threshold;
    int i;
    int found = 0;
    int choice;
    const char *mode;

    setlocale(LC_ALL, "RUS");

    printf("Программа для учёта автобусных маршрутов\n\n");

    for (i = 0; i < COUNT; i++) {
        routes[i] = input_route(i + 1);
    }

    printf("Введите значение среднего расстояния в км: ");
    scanf("%lf", &threshold);
    printf("\n");

    printf("--- Все записи маршрутов ---\n");
    for (i = 0; i < COUNT; i++) {
        print_route(routes[i], i + 1);
    }

    printf("\n--- Маршруты, где среднее расстояние меньше %.2lf км ---\n", threshold);
    for (i = 0; i < COUNT; i++) {
        found += print_short_route(routes[i], i + 1, threshold);
    }
    if (found == 0) {
        printf("Маршрутов, удовлетворяющих заданному условию, не найдено.\n");
    }

    printf("\nВыберите режим работы с файлом:\n");
    printf("1 - Запись в новый файл (перезапись)\n");
    printf("2 - Дозапись в существующий файл\n");
    printf("Ваш выбор (1 или 2): ");

    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Неверный выбор!\n");
        return 1;
    }

    mode = (choice == 1) ? "w" : "a";

    if (writefile(FILENAME, mode, routes, COUNT)) {
        printf("\nДанные успешно записаны в файл %s\n", FILENAME);
    }
    else {
        printf("\nНе удалось записать данные в файл %s\n", FILENAME);
        return 1;
    }

    return 0;
}

struct Busroute input_route(int number) {
    struct Busroute r;

    printf("Ввод данных для маршрута %d:\n", number);
    printf("Введите номер маршрута: ");
    scanf("%d", &r.number);
    printf("Введите начальную остановку (без пробелов): ");
    scanf("%29s", r.startroad);
    printf("Введите конечную остановку (без пробелов): ");
    scanf("%29s", r.stoproad);
    printf("Введите длину маршрута (км): ");
    scanf("%lf", &r.length);
    printf("Введите количество остановок: ");
    scanf("%d", &r.stopcount);
    printf("\n");

    return r;
}

double calculate_distance(double length, int stopcount) {
    if (stopcount <= 1) {
        return 0.0;
    }
    return length / (double)(stopcount - 1);
}

void print_route(struct Busroute r, int number) {
    double dist = calculate_distance(r.length, r.stopcount);

    printf("\nМаршрут %d:\n", number);
    printf("  Номер маршрута: %d\n", r.number);
    printf("  Начальная остановка: %s\n", r.startroad);
    printf("  Конечная остановка: %s\n", r.stoproad);
    printf("  Длина маршрута: %.2lf км\n", r.length);
    printf("  Количество остановок: %d\n", r.stopcount);
    printf("  Среднее расстояние между остановками: %.2lf км\n", dist);
}

int print_short_route(struct Busroute r, int number, double threshold) {
    double dist = calculate_distance(r.length, r.stopcount);

    if (r.stopcount > 1 && dist < threshold) {
        print_route(r, number);
        return 1;
    }
    return 0;
}

int writefile(const char *fname, const char *mode, const struct Busroute routes[], int size) {
    FILE *out;
    int i;

    if ((out = fopen(fname, mode)) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    for (i = 0; i < size; i++) {
        double dist = calculate_distance(routes[i].length, routes[i].stopcount);
        if (fprintf(out, "Номер:%d ; Начало:%s ; Конец:%s ; Длина:%.2lf ; Остановки:%d ; Среднее расстояние:%.2lf\n",
            routes[i].number, routes[i].startroad, routes[i].stoproad,
            routes[i].length, routes[i].stopcount, dist) < 0) {
            printf("Ошибка записи в файл\n");
            fclose(out);
            return 0;
        }
    }

    if (fclose(out) == EOF) {
        printf("Ошибка закрытия файла\n");
        return 0;
    }

    return 1;
}