#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "products.h"

int append_product(ProductList *list, const Product *product) {
    if (list->count == INT_MAX) {
        return 0;
    }
    Product *products = realloc(list->products, (list->count + 1) * sizeof(Product));
    if (products == NULL) {
        return 0;
    }

    list->products = products;
    list->products[list->count] = *product;
    list->count++;
    return 1;
}

void print_product(const Product *product, int number) {
    printf("%d. %s | %s | %d шт. | %d руб.\n", number, product->name,
           product->category, product->quantity, product->price);
}

void print_products(const ProductList *list) {
    if (list->count == 0) {
        printf("В каталоге пока нет товаров.\n");
    }
    for (int i = 0; i < list->count; i++) {
        print_product(&list->products[i], i + 1);
    }
}

void search_products(const ProductList *list) {
    char category[CATEGORY_SIZE];
    int max_price;

    printf("Категория (Enter для пропуска): ");
    if (read_line(stdin, category, sizeof(category)) != 1) {
        printf("Проверьте название категории.\n");
        return;
    }
    printf("Максимальная цена в рублях (0 для пропуска): ");
    if (!read_number(stdin, &max_price)) {
        printf("Введите целую цену в рублях.\n");
        return;
    }

    int found = 0;
    for (int i = 0; i < list->count; i++) {
        const Product *product = &list->products[i];
        if (category[0] != '\0' && strcmp(product->category, category) != 0) {
            continue;
        }
        if (max_price > 0 && product->price > max_price) {
            continue;
        }
        print_product(product, i + 1);
        found = 1;
    }
    if (!found) {
        printf("Товары не найдены.\n");
    }
}

int read_product(Product *product) {
    printf("Название товара: ");
    if (read_line(stdin, product->name, sizeof(product->name)) != 1 ||
        has_text(product->name) == 0) {
        return 0;
    }
    printf("Категория: ");
    if (read_line(stdin, product->category, sizeof(product->category)) != 1 ||
        has_text(product->category) == 0) {
        return 0;
    }
    printf("Остаток на складе: ");
    if (!read_number(stdin, &product->quantity)) {
        return 0;
    }
    printf("Цена в рублях: ");
    if (read_number(stdin, &product->price) == 0 || product->price == 0) {
        return 0;
    }
    return 1;
}

int choose_product(const ProductList *list) {
    print_products(list);
    if (list->count == 0) {
        return -1;
    }
    printf("Введите номер товара (0 для отмены): ");
    int number;
    if (!read_number(stdin, &number) || number > list->count) {
        printf("Такого номера товара нет.\n");
        return -1;
    }
    return number - 1;
}

int add_product(ProductList *list) {
    Product product = {0};
    if (!read_product(&product)) {
        printf("Некорректный ввод.\n");
        return 0;
    }
    if (!append_product(list, &product)) {
        printf("Недостаточно памяти.\n");
        return 0;
    }
    printf("Товар добавлен.\n");
    return 1;
}

int delete_product(ProductList *list) {
    int index = choose_product(list);
    if (index < 0) {
        return 0;
    }
    // Сдвигаем оставшиеся товары на одну позицию влево.
    for (int i = index; i < list->count - 1; i++) {
        list->products[i] = list->products[i + 1];
    }
    list->count--;
    printf("Товар удалён.\n");
    return 1;
}

int edit_product(ProductList *list) {
    int index = choose_product(list);
    if (index < 0) {
        return 0;
    }

    Product product = {0};
    if (!read_product(&product)) {
        printf("Некорректный ввод.\n");
        return 0;
    }
    list->products[index] = product;
    printf("Товар изменён.\n");
    return 1;
}
