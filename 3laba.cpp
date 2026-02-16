#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>
#include <algorithm>
#include <clocale>
#include <windows.h>
#include <stdexcept>
#include <sstream>

using namespace std;

// ==================== НАСТРОЙКА ЛОКАЛИ ====================
void setupRussianLocale() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");
}

// ==================== ПРОВЕРКИ ВВОДА ====================
bool isValidFIOChar(unsigned char c) {
    if (c >= '0' && c <= '9') return false;
    if (c < 32 || c == 127) return false;
    if (c == ' ' || c == '-') return true;

    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        return true;

    if (c >= 128) return true;

    return false;
}

string inputName(const string& msg) {
    while (true) {
        cout << msg;
        string s;
        getline(cin, s);

        size_t start = s.find_first_not_of(" \t\r\n");
        size_t end = s.find_last_not_of(" \t\r\n");

        if (start == string::npos) {
            cout << "Ошибка: строка не может быть пустой.\n";
            continue;
        }

        s = s.substr(start, end - start + 1);

        bool ok = true;
        for (unsigned char c : s) {
            if (!isValidFIOChar(c)) {
                ok = false;
                break;
            }
        }

        if (!ok) {
            cout << "Ошибка: ФИО может содержать только буквы, пробелы и дефисы.\n";
            continue;
        }

        return s;
    }
}

string inputPassport(const string& msg, bool& shouldCheckUnique, bool checkUnique = false) {
    while (true) {
        cout << msg;
        string s;
        getline(cin, s);

        while (!s.empty() && isspace((unsigned char)s.front())) s.erase(s.begin());
        while (!s.empty() && isspace((unsigned char)s.back()))  s.pop_back();

        if (s.empty()) {
            cout << "Ошибка: паспорт не может быть пустым.\n";
            continue;
        }

        bool digits = true;
        for (char c : s)
            if (!isdigit((unsigned char)c)) digits = false;

        if (!digits) {
            cout << "Ошибка: паспорт должен состоять только из цифр.\n";
            continue;
        }

        if (s.size() < 10) {
            cout << "Ошибка: длина паспорта должна быть минимум 10 цифр.\n";
            continue;
        }

        shouldCheckUnique = checkUnique;
        return s;
    }
}

string inputDirection(const string& msg) {
    while (true) {
        cout << msg;
        string s;
        getline(cin, s);

        size_t start = s.find_first_not_of(" \t\r\n");
        size_t end = s.find_last_not_of(" \t\r\n");

        if (start == string::npos) {
            cout << "Ошибка: направление не может быть пустым.\n";
            continue;
        }

        s = s.substr(start, end - start + 1);

        return s;
    }
}

double inputPositiveDouble(const string& prompt, double maxValue = 1e9, double minValue = 0) {
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);

        // Удаляем пробелы в начале и конце
        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);

        if (input.empty()) {
            cout << "Ошибка: введите число.\n";
            continue;
        }

        // Заменяем запятые на точки для корректного преобразования
        for (char& c : input) {
            if (c == ',') c = '.';
        }

        // Используем stringstream для корректного преобразования
        stringstream ss(input);
        double x;

        // Пробуем извлечь число
        if (!(ss >> x)) {
            cout << "Ошибка: введите корректное число.\n";
            continue;
        }

        // Проверяем, что в строке не осталось лишних символов
        string remaining;
        if (ss >> remaining) {
            cout << "Ошибка: обнаружены лишние символы: '" << remaining << "'\n";
            continue;
        }

        if (x <= minValue) {
            cout << "Ошибка: число должно быть > " << minValue << ".\n";
            continue;
        }

        if (x > maxValue) {
            cout << "Ошибка: число не должно превышать "
                << fixed << setprecision(2) << maxValue << ".\n";
            continue;
        }

        return x;
    }
}

int inputInt(const string& msg, int a, int b) {
    while (true) {
        cout << msg;
        string input;
        getline(cin, input);

        // Удаляем пробелы
        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);

        if (input.empty()) {
            cout << "Ошибка: требуется целое число.\n";
            continue;
        }

        // Проверяем, что в строке нет десятичных разделителей
        if (input.find_first_of(".,") != string::npos) {
            cout << "Ошибка: требуется целое число, а не десятичное.\n";
            continue;
        }

        try {
            int x = stoi(input);
            if (x < a || x > b) {
                cout << "Ошибка. Диапазон: [" << a << ", " << b << "]\n";
                continue;
            }
            return x;
        }
        catch (...) {
            cout << "Ошибка: требуется целое число.\n";
        }
    }
}

// ==================== ИСКЛЮЧЕНИЯ ====================
class CompanyException : public std::exception {
protected:
    string message;
public:
    explicit CompanyException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class DuplicateDirectionException : public CompanyException {
public:
    explicit DuplicateDirectionException(const string& dir)
        : CompanyException("Ошибка: тариф для направления '" + dir + "' уже существует") {
    }
};

class DirectionNotFoundException : public CompanyException {
public:
    explicit DirectionNotFoundException(const string& dir)
        : CompanyException("Ошибка: направление '" + dir + "' не найдено") {
    }
};

class ClientNotFoundException : public CompanyException {
public:
    explicit ClientNotFoundException(const string& passport)
        : CompanyException("Ошибка: клиент с паспортом '" + passport + "' не найден") {
    }
};

class InvalidPriceException : public CompanyException {
public:
    InvalidPriceException()
        : CompanyException("Ошибка: цена должна быть положительной") {
    }
};

class InvalidVolumeException : public CompanyException {
public:
    InvalidVolumeException()
        : CompanyException("Ошибка: объем должен быть положительным") {
    }
};

class InvalidDiscountException : public CompanyException {
public:
    explicit InvalidDiscountException(const string& msg)
        : CompanyException("Ошибка: " + msg) {
    }
};

// ==================== ИНТЕРФЕЙС СТРАТЕГИИ ====================
class IDiscountStrategy {
public:
    virtual ~IDiscountStrategy() = default;
    virtual double applyDiscount(double price) const = 0;
    virtual string getStrategyName() const = 0;
    virtual IDiscountStrategy* clone() const = 0;
    virtual void validateDiscount(double basePrice) const {} // Проверка валидности скидки
};

// ==================== КОНКРЕТНЫЕ СТРАТЕГИИ ====================
class NoDiscountStrategy : public IDiscountStrategy {
public:
    double applyDiscount(double price) const override {
        return price; // Возвращаем цену без изменений
    }

    string getStrategyName() const override {
        return "Без скидки";
    }

    NoDiscountStrategy* clone() const override {
        return new NoDiscountStrategy(*this);
    }
};

class PercentageDiscountStrategy : public IDiscountStrategy {
private:
    double discountPercent;
public:
    explicit PercentageDiscountStrategy(double percent) : discountPercent(percent) {
        if (percent < 0 || percent > 100) {
            throw InvalidDiscountException("скидка должна быть в диапазоне 0-100%");
        }
    }

    double applyDiscount(double price) const override {
        double result = price * (1 - discountPercent / 100.0);
        return (result > 0) ? result : 0;
    }

    string getStrategyName() const override {
        return "Скидка " + to_string((int)discountPercent) + "%";
    }

    PercentageDiscountStrategy* clone() const override {
        return new PercentageDiscountStrategy(*this);
    }

    double getDiscountPercent() const { return discountPercent; }
};

class FixedDiscountStrategy : public IDiscountStrategy {
private:
    double fixedAmount;
public:
    explicit FixedDiscountStrategy(double amount) : fixedAmount(amount) {
        if (amount < 0) {
            throw InvalidDiscountException("фиксированная скидка должна быть положительной");
        }
    }

    double applyDiscount(double price) const override {
        double result = price - fixedAmount;
        return (result > 0) ? result : 0;
    }

    string getStrategyName() const override {
        stringstream ss;
        ss << fixed << setprecision(2) << fixedAmount;
        return "Фиксированная скидка " + ss.str() + " RUB";
    }

    FixedDiscountStrategy* clone() const override {
        return new FixedDiscountStrategy(*this);
    }

    double getFixedAmount() const { return fixedAmount; }

    void validateDiscount(double basePrice) const override {
        if (fixedAmount >= basePrice) {
            stringstream ss1, ss2;
            ss1 << fixed << setprecision(2) << fixedAmount;
            ss2 << fixed << setprecision(2) << basePrice;
            throw InvalidDiscountException("фиксированная скидка (" +
                ss1.str() + " RUB) не может быть больше или равна базовой цене (" +
                ss2.str() + " RUB)");
        }
    }
};

// ==================== КЛАСС ТАРИФА ====================
class Tariff {
private:
    string name;
    double basePrice;
    unique_ptr<IDiscountStrategy> discountStrategy;

public:
    Tariff(const string& n, double price, IDiscountStrategy* strategy = nullptr)
        : name(n), basePrice(price) {
        if (price <= 0) throw InvalidPriceException();

        if (strategy) {
            // Проверяем валидность скидки перед созданием
            strategy->validateDiscount(price);
            discountStrategy.reset(strategy->clone());
        }
        else {
            discountStrategy.reset(new NoDiscountStrategy());
        }
    }

    Tariff(const Tariff& other)
        : name(other.name), basePrice(other.basePrice),
        discountStrategy(other.discountStrategy ? other.discountStrategy->clone() : nullptr) {
    }

    Tariff& operator=(const Tariff& other) {
        if (this != &other) {
            name = other.name;
            basePrice = other.basePrice;
            discountStrategy.reset(other.discountStrategy ? other.discountStrategy->clone() : nullptr);
        }
        return *this;
    }

    string getName() const { return name; }
    double getBasePrice() const { return basePrice; }

    double getFinalPrice() const {
        return discountStrategy->applyDiscount(basePrice);
    }

    string getDiscountInfo() const {
        return discountStrategy->getStrategyName();
    }

    void setDiscountStrategy(IDiscountStrategy* strategy) {
        if (strategy) {
            strategy->validateDiscount(basePrice);
            discountStrategy.reset(strategy->clone());
        }
        else {
            discountStrategy.reset(new NoDiscountStrategy());
        }
    }

    bool hasDiscount() const {
        return dynamic_cast<NoDiscountStrategy*>(discountStrategy.get()) == nullptr;
    }
};

// ==================== КЛАСС КЛИЕНТА ====================
class Client {
private:
    string passport;
    string fullName;

public:
    Client(const string& pass, const string& name)
        : passport(pass), fullName(name) {
        if (pass.empty() || name.empty()) {
            throw CompanyException("Ошибка: паспорт и ФИО не могут быть пустыми");
        }
    }

    string getPassport() const { return passport; }
    string getName() const { return fullName; }
};

// ==================== КЛАСС ЗАКАЗА ====================
class Order {
private:
    string clientPassport;
    string tariffName;
    double volume;
    double totalCost;

public:
    Order(const string& passport, const string& tariff, double vol, double cost)
        : clientPassport(passport), tariffName(tariff), volume(vol), totalCost(cost) {
        if (vol <= 0) throw InvalidVolumeException();
        if (cost < 0) throw CompanyException("Ошибка: стоимость не может быть отрицательной");
    }

    string getClientPassport() const { return clientPassport; }
    string getTariffName() const { return tariffName; }
    double getVolume() const { return volume; }
    double getCost() const { return totalCost; }
};

// ==================== КЛАСС КОМПАНИИ ====================
class CargoCompany {
private:
    vector<Tariff> tariffs;
    vector<Client> clients;
    vector<Order> orders;

public:
    CargoCompany() = default;

    // ==================== МЕТОДЫ ДЛЯ ТАРИФОВ ====================
    bool directionExists(const string& dir) const {
        for (const auto& t : tariffs)
            if (t.getName() == dir)
                return true;
        return false;
    }

    void addTariff(const string& name, double price, IDiscountStrategy* strategy = nullptr) {
        if (directionExists(name)) {
            throw DuplicateDirectionException(name);
        }

        tariffs.emplace_back(name, price, strategy);
    }

    const Tariff* findMinPriceTariff() const {
        if (tariffs.empty()) {
            return nullptr;
        }

        const Tariff* minTariff = &tariffs[0];
        double minPrice = minTariff->getFinalPrice();

        for (const auto& tariff : tariffs) {
            double currentPrice = tariff.getFinalPrice();
            if (currentPrice < minPrice) {
                minPrice = currentPrice;
                minTariff = &tariff;
            }
        }

        return minTariff;
    }

    const Tariff* findTariffByName(const string& name) const {
        for (const auto& tariff : tariffs) {
            if (tariff.getName() == name) {
                return &tariff;
            }
        }
        return nullptr;
    }

    // ==================== МЕТОДЫ ДЛЯ КЛИЕНТОВ ====================
    bool clientExists(const string& passport) const {
        for (const auto& c : clients)
            if (c.getPassport() == passport)
                return true;
        return false;
    }

    void addClient(const string& passport, const string& name) {
        if (clientExists(passport)) {
            throw CompanyException("Ошибка: клиент с таким паспортом уже существует");
        }

        clients.emplace_back(passport, name);
    }

    const Client* findClientByPassport(const string& passport) const {
        for (const auto& client : clients) {
            if (client.getPassport() == passport) {
                return &client;
            }
        }
        return nullptr;
    }

    // ==================== МЕТОДЫ ДЛЯ ЗАКАЗОВ ====================
    void createOrder(const string& passport, const string& tariffName, double volume) {
        const Client* client = findClientByPassport(passport);
        if (!client) {
            throw ClientNotFoundException(passport);
        }

        const Tariff* tariff = findTariffByName(tariffName);
        if (!tariff) {
            throw DirectionNotFoundException(tariffName);
        }

        if (volume <= 0) {
            throw InvalidVolumeException();
        }

        double pricePerTon = tariff->getFinalPrice();
        double totalCost = pricePerTon * volume;

        // Проверка максимальной стоимости
        const double MAX_ORDER_COST = 100000000.0;
        if (totalCost > MAX_ORDER_COST) {
            throw CompanyException("Ошибка: стоимость заказа превышает максимально допустимую (100,000,000 RUB)");
        }

        orders.emplace_back(passport, tariffName, volume, totalCost);
    }

    double getTotalForClient(const string& passport) const {
        double sum = 0;
        for (const auto& order : orders) {
            if (order.getClientPassport() == passport) {
                sum += order.getCost();
            }
        }
        return sum;
    }

    double getTotalAll() const {
        double sum = 0;
        for (const auto& order : orders) {
            sum += order.getCost();
        }
        return sum;
    }

    // ==================== МЕТОДЫ ДЛЯ ОТОБРАЖЕНИЯ ====================
    void listTariffs() const {
        if (tariffs.empty()) {
            cout << "Тарифы отсутствуют.\n";
            return;
        }
        cout << "\n=== Список всех тарифы ===\n";
        for (size_t i = 0; i < tariffs.size(); i++) {
            const auto& tariff = tariffs[i];
            cout << i + 1 << ". " << tariff.getName()
                << "\n   Базовая цена: " << fixed << setprecision(2) << tariff.getBasePrice() << " RUB/тонна"
                << "\n   Скидка: " << tariff.getDiscountInfo()
                << "\n   Итоговая цена: " << fixed << setprecision(2) << tariff.getFinalPrice() << " RUB/тонна\n";
        }
    }

    void listClients() const {
        if (clients.empty()) {
            cout << "Клиенты отсутствуют.\n";
            return;
        }
        cout << "\n=== Список всех клиентов ===\n";
        for (size_t i = 0; i < clients.size(); i++) {
            const auto& client = clients[i];
            cout << i + 1 << ". " << client.getName()
                << " — паспорт: " << client.getPassport() << "\n";
        }
    }

    void displayMinPriceTariff() const {
        const Tariff* minTariff = findMinPriceTariff();
        if (!minTariff) {
            cout << "Тарифы отсутствуют.\n";
            return;
        }

        cout << "\n=== Тариф с минимальной стоимостью ===\n";
        cout << "Название: " << minTariff->getName() << "\n";
        cout << "Базовая цена: " << fixed << setprecision(2) << minTariff->getBasePrice() << " RUB/тонна\n";
        cout << "Стратегия скидки: " << minTariff->getDiscountInfo() << "\n";
        cout << "Итоговая цена: " << fixed << setprecision(2) << minTariff->getFinalPrice() << " RUB/тонна\n";
    }

    size_t getTariffCount() const { return tariffs.size(); }
    size_t getClientCount() const { return clients.size(); }
    size_t getOrderCount() const { return orders.size(); }
};

// ==================== ГЛАВНОЕ МЕНЮ ====================
void printMenu() {
    cout << "\nМеню фирмы грузоперевозок:\n"
        << "1. Ввести тариф\n"
        << "2. Зарегистрировать клиента\n"
        << "3. Оформить заказ\n"
        << "4. Найти тариф с минимальной стоимостью\n"
        << "5. Показать сумму заказов клиента\n"
        << "6. Показать суммарную стоимость всех заказов\n"
        << "7. Показать все тарифы\n"
        << "8. Показать всех клиентов\n"
        << "9. Статистика\n"
        << "0. Выход\n";
}

void printDiscountMenu() {
    cout << "\nВыберите тип скидки:\n"
        << "1. Без скидки\n"
        << "2. Процентная скидка\n"
        << "3. Фиксированная скидка\n";
}

int main() {
    setupRussianLocale();

    CargoCompany company;

    cout << "Добро пожаловать в систему управления грузоперевозками!\n";

    try {
        while (true) {
            printMenu();
            int choice = inputInt("Выберите действие: ", 0, 9);

            if (choice == 0) {
                cout << "Выход.\n";
                break;
            }

            switch (choice) {
            case 1: {
                string dir = inputDirection("Введите название тарифа: ");

                double price = inputPositiveDouble("Введите базовую цену за тонну (RUB): ", 10000000.0, 0.01);

                printDiscountMenu();
                int discountType = inputInt("Ваш выбор: ", 1, 3);

                IDiscountStrategy* strategy = nullptr;
                try {
                    switch (discountType) {
                    case 1:
                        strategy = new NoDiscountStrategy();
                        break;
                    case 2: {
                        double percent = inputPositiveDouble("Введите размер скидки (%): ", 100, 0);
                        strategy = new PercentageDiscountStrategy(percent);
                        break;
                    }
                    case 3: {
                        // Максимальная скидка - цена минус 0.01 RUB
                        double maxDiscount = price - 0.01;
                        if (maxDiscount <= 0) {
                            cout << "Ошибка: цена слишком низкая для фиксированной скидки.\n";
                            break;
                        }

                        double amount = inputPositiveDouble("Введите фиксированную скидку (RUB): ", maxDiscount, 0);
                        strategy = new FixedDiscountStrategy(amount);
                        break;
                    }
                    }

                    if (strategy) {
                        company.addTariff(dir, price, strategy);
                        cout << "Тариф добавлен.\n";
                    }
                }
                catch (const CompanyException& e) {
                    cout << e.what() << "\n";
                }

                delete strategy;
                break;
            }

            case 2: {
                bool shouldCheckUnique = false;
                string passport = inputPassport("Введите номер паспорта: ", shouldCheckUnique, true);
                string name = inputName("Введите ФИО: ");

                try {
                    company.addClient(passport, name);
                    cout << "Клиент зарегистрирован.\n";
                }
                catch (const CompanyException& e) {
                    cout << e.what() << "\n";
                }
                break;
            }

            case 3: {
                bool shouldCheckUnique = false;
                string passport = inputPassport("Введите паспорт клиента: ", shouldCheckUnique);

                if (!company.clientExists(passport)) {
                    cout << "Ошибка: клиента с таким паспортом нет.\n";
                    break;
                }

                string dir = inputDirection("Введите название тарифа: ");

                if (!company.directionExists(dir)) {
                    cout << "Ошибка: тариф \"" << dir << "\" отсутствует.\n";
                    break;
                }

                double vol = inputPositiveDouble("Введите объём груза (тонн): ", 10000.0, 0.01);

                try {
                    company.createOrder(passport, dir, vol);

                    const Tariff* tariff = company.findTariffByName(dir);
                    if (tariff) {
                        double cost = tariff->getFinalPrice() * vol;
                        cout << "Заказ оформлен. Стоимость: "
                            << fixed << setprecision(2) << cost << " RUB\n";
                    }
                }
                catch (const CompanyException& e) {
                    cout << e.what() << "\n";
                }
                break;
            }

            case 4:
                company.displayMinPriceTariff();
                break;

            case 5: {
                bool shouldCheckUnique = false;
                string passport = inputPassport("Введите паспорт клиента: ", shouldCheckUnique);

                if (!company.clientExists(passport)) {
                    cout << "Ошибка: клиент не найден.\n";
                    break;
                }

                double sum = company.getTotalForClient(passport);
                cout << "Сумма заказов клиента: "
                    << fixed << setprecision(2) << sum << " RUB\n";
                break;
            }

            case 6: {
                double total = company.getTotalAll();
                cout << "Суммарная стоимость всех заказов: "
                    << fixed << setprecision(2) << total << " RUB\n";
                break;
            }

            case 7:
                company.listTariffs();
                break;

            case 8:
                company.listClients();
                break;

            case 9: {
                cout << "\n=== Статистика компании ===\n";
                cout << "Количество тарифов: " << company.getTariffCount() << "\n";
                cout << "Количество клиентов: " << company.getClientCount() << "\n";
                cout << "Количество заказов: " << company.getOrderCount() << "\n";

                const Tariff* minTariff = company.findMinPriceTariff();
                if (minTariff) {
                    cout << "Тариф с минимальной ценой: " << minTariff->getName()
                        << " (" << fixed << setprecision(2) << minTariff->getFinalPrice() << " RUB/тонна)\n";
                }
                break;
            }
            }
        }
    }
    catch (...) {
        cout << "Критическая ошибка в работе программы.\n";
    }

    return 0;
}