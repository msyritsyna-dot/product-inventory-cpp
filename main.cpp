#include <conio.h>
#include <string.h>
#include <iostream>
#include <Windows.h>
#include <stdexcept> // Для обработки исключений
#include <fstream>   // Для работы с файлами
using namespace std;

struct date // срок хранения
{
    int month;
    int day;
};

class Product {
    date date;
    char name[30];
    char company[30];
    int price;
    int kol;
public:
    Product();
    char* getname() { return name; };
    int getprice() { return price; }
    int getday() { return date.day; }
    int getmonth() { return date.month; }
    void show();

    // Перегрузка операторов
    friend ostream& operator<<(ostream& os, const Product& product) {
        os << product.name << "\n"
            << product.company << "\n"
            << product.price << "\n"
            << product.kol << "\n"
            << product.date.day << " "
            << product.date.month << "\n";
        return os;
    }

    friend istream& operator>>(istream& is, Product& product) {
        cout << "Введите наименование продукта: "; is >> product.name;
        cout << "Введите производителя: "; is >> product.company;
        cout << "Введите цену товара: "; is >> product.price;
        cout << "Введите количество данного продукта: "; is >> product.kol;
        cout << "Введите до какого числа годен:\n";
        cout << "День: "; is >> product.date.day;
        cout << "Номер месяца: "; is >> product.date.month;
        return is;
    }
};

Product::Product() {
    // Конструктор по умолчанию
}

void Product::show() {
    cout << *this; // Используем перегруженный оператор вывода
}

void showName(Product spis[], int n) {
    char name[20];
    cout << "Введите искомое наименование: ";  cin >> name;
    for (int i = 0; i < n; i++) {
        if (strcmp(spis[i].getname(), name) == 0) {
            spis[i].show();
            cout << endl;
        }
    }
}

void showNamePrice(Product spis[], int n) {
    char name[20];
    int price;
    cout << "Введите искомое наименование и предельную цену:\n";
    cout << "Наименование: "; cin >> name;
    cout << "Цена: "; cin >> price;
    cout << endl;
    for (int i = 0; i < n; i++) {
        if (strcmp(spis[i].getname(), name) == 0 && spis[i].getprice() <= price) {
            spis[i].show();
            cout << endl;
        }
    }
}

void showDate(Product spis[], int n) {
    int month;
    int day;
    cout << "Введите желаемый срок:\n";
    cout << "День: "; cin >> day;
    cout << "Номер месяца: "; cin >> month;
    bool found = false;
    for (int i = 0; i < n; i++) {
        if (spis[i].getday() >= day && spis[i].getmonth() >= month) {
            spis[i].show();
            cout << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "Продуктов, удовлетворяющих условию, не имеется.\n";
    }
}

//========= Функции для работы с файлами =============
void saveToFile(const char* filename, Product* products, int n) {
    ofstream out(filename);
    if (!out) {
        cerr << "Ошибка открытия файла для записи.\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        out << products[i];
    }
    out.close();
}

void loadFromFile(const char* filename, Product* products, int& n) {
    ifstream in(filename);
    if (!in) {
        cerr << "Ошибка открытия файла для чтения.\n";
        return;
    }

    n = 0;
    while (in && n < 100) { // Ограничение на количество продуктов
        in >> products[n];
        if (in) n++;
    }
    in.close();
}

//=========    main   ================
int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Product* product;
    int n, num;
    bool menu = true;

    cout << "Введите количество товаров: ";
    cin >> n;

    try {
        product = new Product[n]; // Динамическое выделение памяти
    }
    catch (bad_alloc& e) {
        cerr << "Ошибка: недостаточно памяти для выделения массива продуктов.\n";
        return 1; // Завершение программы с ошибкой
    }

    for (int i = 0; i < n; i++) {
        cout << "Продукт №" << i + 1 << "\n==============================\n";
        cin >> product[i]; // Используем перегруженный оператор ввода
        cout << endl;
    }

    // Сохранение в файл
    saveToFile("products.txt", product, n);

    // Загрузка из файла
    int loadedCount = 0;
    loadFromFile("products.txt", product, loadedCount);
    cout << "Загружено продуктов: " << loadedCount << endl;

    while (menu) {
        cout << "Меню:\n";
        cout << "1 - список товаров для заданного наименования;\n";
        cout << "2 - список товаров для заданного наименования, цена которых не превышает указанной;\n";
        cout << "3 - список товаров, срок хранения которых больше заданного.\n";
        cout << "4 - выйти из программы\n";
        cout << "Выберите необходимый пункт меню: ";
        cin >> num;
        cout << endl;
        switch (num) {
        case 1:
            showName(product, loadedCount);
            break;
        case 2:
            showNamePrice(product, loadedCount);
            break;
        case 3:
            showDate(product, loadedCount);
            break;
        case 4:
            menu = false;
            break;
        default:
            cout << "Некорректный ввод, попробуйте еще раз.\n";
            break;
        }
    }

    delete[] product; // Освобождение динамической памяти
    return 0;
}