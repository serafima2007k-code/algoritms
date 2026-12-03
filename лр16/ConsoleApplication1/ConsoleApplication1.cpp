#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <memory>

using namespace std;

class PricingStrategy {
public:
    virtual ~PricingStrategy() = default;
    virtual double calculatePrice(double basePrice) const = 0;
};

class NoDiscount : public PricingStrategy {
public:
    double calculatePrice(double basePrice) const override { return basePrice; }
};

class StudentDiscount : public PricingStrategy {
public:
    double calculatePrice(double basePrice) const override { return basePrice * 0.5; }
};

class VIPDiscount : public PricingStrategy {
public:
    double calculatePrice(double basePrice) const override { return basePrice * 1.2; }
};

class Ticket {
protected:
    string movie;
    string hall;
    int row, seat;
    double basePrice;
    shared_ptr<PricingStrategy> pricing;

public:
    Ticket(string m, string h, int r, int s, double base)
        : movie(m), hall(h), row(r), seat(s), basePrice(base) {
    }

    virtual ~Ticket() {}

    virtual string getType() const = 0;

    double getFinalPrice() const {
        return pricing ? pricing->calculatePrice(basePrice) : basePrice;
    }

    void setStrategy(shared_ptr<PricingStrategy> p) { pricing = p; }

    virtual void showInfo() const {
        cout << "[" << getType() << "] Фильм: " << movie
            << " | Зал: " << hall
            << " | Место: " << row << "-" << seat
            << " | Цена: " << getFinalPrice() << " руб.\n";
    }

    virtual string serialize() const {
        return getType() + " " + movie + " " + hall + " " +
            to_string(row) + " " + to_string(seat) + " " + to_string(basePrice);
    }
};

class StandardTicket : public Ticket {
public:
    StandardTicket(string m, string h, int r, int s, double base)
        : Ticket(m, h, r, s, base) {
        setStrategy(make_shared<NoDiscount>());
    }
    string getType() const override { return "Standard"; }
};

class StudentTicket : public Ticket {
public:
    StudentTicket(string m, string h, int r, int s, double base)
        : Ticket(m, h, r, s, base) {
        setStrategy(make_shared<StudentDiscount>());
    }
    string getType() const override { return "Student"; }
};

class VIPTicket : public Ticket {
public:
    VIPTicket(string m, string h, int r, int s, double base)
        : Ticket(m, h, r, s, base) {
        setStrategy(make_shared<VIPDiscount>());
    }
    string getType() const override { return "VIP"; }
};

class CinemaSystem {
private:
    vector<shared_ptr<Ticket>> tickets;

public:
    void addTicket(shared_ptr<Ticket> t) {
        tickets.push_back(t);
        cout << "Билет успешно добавлен!\n";
    }

    void showAll() const {
        if (tickets.empty()) { cout << "Список билетов пуст.\n"; return; }
        cout << "\n--- ПРОДАЖИ БИЛЕТОВ ---\n";
        for (const auto& t : tickets) t->showInfo();
    }

    void saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out) { cout << "Ошибка открытия файла!\n"; return; }
        for (const auto& t : tickets) out << t->serialize() << "\n";
        cout << "Данные сохранены в " << filename << "\n";
    }

    void loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in) { cout << "Ошибка чтения файла!\n"; return; }

        tickets.clear();
        string type, movie, hall;
        int row, seat;
        double basePrice;

        while (in >> type >> movie >> hall >> row >> seat >> basePrice) {
            if (type == "Standard") tickets.push_back(make_shared<StandardTicket>(movie, hall, row, seat, basePrice));
            else if (type == "Student") tickets.push_back(make_shared<StudentTicket>(movie, hall, row, seat, basePrice));
            else if (type == "VIP") tickets.push_back(make_shared<VIPTicket>(movie, hall, row, seat, basePrice));
        }
        cout << "Данные загружены из " << filename << "\n";
    }
};


int main() {
    setlocale(LC_ALL, "ru");
    CinemaSystem cinema;
    int choice;

    do {
        cout << "\n=== СИСТЕМА УПРАВЛЕНИЯ КИНОТЕАТРОМ ===\n";
        cout << "1. Продать стандартный билет (300 руб.)\n";
        cout << "2. Продать студенческий билет (скидка 50%)\n";
        cout << "3. Продать VIP билет (+20% к цене)\n";
        cout << "4. Показать все проданные билеты\n";
        cout << "5. Сохранить в файл\n";
        cout << "6. Загрузить из файла\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        string movie, hall;
        int row, seat;

        switch (choice) {
        case 1:
            cout << "Фильм: "; cin >> movie;
            cout << "Зал: "; cin >> hall;
            cout << "Ряд: "; cin >> row;
            cout << "Место: "; cin >> seat;
            cinema.addTicket(make_shared<StandardTicket>(movie, hall, row, seat, 300.0));
            break;
        case 2:
            cout << "Фильм: "; cin >> movie;
            cout << "Зал: "; cin >> hall;
            cout << "Ряд: "; cin >> row;
            cout << "Место: "; cin >> seat;
            cinema.addTicket(make_shared<StudentTicket>(movie, hall, row, seat, 300.0));
            break;
        case 3:
            cout << "Фильм: "; cin >> movie;
            cout << "Зал: "; cin >> hall;
            cout << "Ряд: "; cin >> row;
            cout << "Место: "; cin >> seat;
            cinema.addTicket(make_shared<VIPTicket>(movie, hall, row, seat, 300.0));
            break;
        case 4: cinema.showAll(); break;
        case 5: cinema.saveToFile("tickets.txt"); break;
        case 6: cinema.loadFromFile("tickets.txt"); break;
        case 0: cout << "Выход...\n"; break;
        default: cout << "Неверный выбор!\n";
        }
    } while (choice != 0);

    return 0;
}