#include <iostream>
#include <cstring> // для strcpy
#include <string>

class Car
{
private:
    int cylinder;
    int power;
    char *mark; // динамически выделяемая строка
    static int objectCount; // счётчик объектов

public:
    // конструктор без параметров
    Car()
    {
        cylinder = 6;
        power = 350;
        mark = new char[strlen("Chrysler") + 1];
        strcpy(mark, "Chrysler");
        ++objectCount; // добавляется счётчик при создании
    }

    // конструктор с параметрами
    Car(int c, int p, const char *m) : cylinder(c), power(p), mark(new char[strlen(m) + 1])
    {
        strcpy(mark, m);
        ++objectCount; // добавляется счётчик при создании
    }

    // Конструктор копирования
    Car(const Car &other)
        : cylinder(other.cylinder), power(other.power), mark(new char[strlen(other.mark) + 1])
    {
        strcpy(mark, other.mark);
        ++objectCount; // добавляется счётчик при создании
    }

    // Геттеры
    int getCylinder() const { return cylinder; }
    int getPower() const { return power; }
    const char *getMark() const { return mark; }

    // Сеттеры
    void setCylinder(int set_cylinder) { cylinder = set_cylinder; }
    void setPower(int set_power) { power = set_power; }
    void setMark(const char *set_mark) { 
        
        delete[] mark; // освобождаем старую память для избежания утечки памяти после присваивания новго значения
        mark = new char[strlen(set_mark) + 1];
        strcpy(mark, set_mark);
    }

    // перегрузка оператора присваивания 
    Car &operator=(const Car &other)
    {
        // Проверка на самоприсваивание
        if (this == &other)
        {
            return *this;
        }

        // Освобождаем старые ресурсы
        delete[] mark; // удаляем старую строку для избежания утечки памяти после присваивания

        // Выделяем новую память и копируем данные
        mark = new char[strlen(other.mark) + 1];
        strcpy(mark, other.mark);

        // Копируем остальные поля
        cylinder = other.cylinder;
        power = other.power;

        // Возвращаем текущий объект
        return *this;
    }

    // Деструктор
    ~Car()
    {
        delete[] mark; // очистка динамически выделенной памяти
        --objectCount; // убавляется счётчик при удалении объекта
    }

    // Дружественные функции для перегрузки операторов ввода/вывода (т.к. они не являются объектами данного класса)
    friend std::ostream& operator<<(std::ostream& os, const Car& car);
    friend std::istream& operator>>(std::istream& is, Car& car);

    // Дружественная функция возвращает количество объектов
    friend int count(); 
};

// Определение статической переменной для подсчёта
int Car::objectCount = 0;

// Перегрузка оператора вывода
std::ostream& operator<<(std::ostream& os, const Car& car)
{
    os << "Model: " << car.mark
       << ", Cylinder: " << car.cylinder
       << ", Power: " << car.power << " horse powers";
    return os;
}

// Перегрузка оператора ввода
std::istream& operator>>(std::istream& is, Car& car)
{
    int p, c;
    std::string mark;

    std::cout << "Enter model: ";
    std::getline(is >> std::ws, mark); // std::ws — пропускает пробелы

    std::cout << "Enter cylinder ammount: ";
    is >> c;

    std::cout << "Enter power (h/p): ";
    is >> p;

    // Обновляем объект
    car.setCylinder(c);
    car.setPower(p);
    car.setMark(mark.c_str());

    return is;
}

// Грузовик
class Lorry : public Car
{
private:
    int cargoWeight; // грузоподъёмность

public:
    // Конструктор по умолчанию
    Lorry() : Car(), cargoWeight(1) {}

    // Конструктор с параметрами
    Lorry(int c, int p, const char *m, int weight)
        : Car(c, p, m), cargoWeight(weight)
    {
    }

    // Геттер и сеттер для cargoWeight
    int getCargoWeight() const { return cargoWeight; }
    void setCargoWeight(int weight) { cargoWeight = weight; }


    // Дружественные функции для перегрузки ввода/вывода (чтобы вывод и ввод информации происходил единообразно с базовым классом)
    friend std::ostream& operator<<(std::ostream& os, const Lorry& lorry);
    friend std::istream& operator>>(std::istream& is, Lorry& lorry);
};

// Вывод для Lorry
std::ostream& operator<<(std::ostream& os, const Lorry& lorry)
{
    os << static_cast<const Car&>(lorry)  // выводим как Car
       << ", Cargo weight: " << lorry.cargoWeight << " tons";
    return os;
}

// Ввод для Lorry
std::istream& operator>>(std::istream& is, Lorry& lorry)
{
    // Сначала вводим данные как для Car
    Car& base = lorry; // приводим к базовому классу
    std::cout << "=== Entering lorry data ===\n";
    std::cout << "Enter car data:\n";
    is >> base;

    int weight;
    std::cout << "Enter cargo weight (tons): ";
    is >> weight;
    lorry.setCargoWeight(weight);

    return is;
}

// Дружественная функция счётчика
int count()
{
    return Car::objectCount;
}

int main()
{
    Car c1;
    std::cout << "=== Enter car data ===\n";
    std::cin >> c1;
    std::cout << "Your input: " << c1 << std::endl;

    Lorry lorry;
    std::cout << "\nEntre lorry data:\n";
    std::cin >> lorry;
    std::cout << "Your input: " << lorry << std::endl;

    std::cout << "Objects total: " << count() << "\n";

    Car car1;
    std::cout << "Objects total: " << count() << "\n";

    Lorry lorry2(6, 400, "Volvo", 10);
    std::cout << "Objects total after adding Lorry: " << count() << "\n";

    {
        Car car2 = car1;
        std::cout << "Adding another Car: " << count() << "\n";
    }
    std::cout << "After Car destructor: " << count() << "\n";

    car1 = lorry2;

    std::cout << "New car 1: " <<car1<<"\n";

    return 0;
}

