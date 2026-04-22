#include <iostream>
#include <conio.h>
using namespace std;

template <typename T>
class List
{
private:
    struct Node
    {
        T data;
        Node *next;
    };

    Node *head;
    Node *tail;

public:
    List() : head(nullptr), tail(nullptr) {}

    // Добавление в конец
    void push_back(T value)
    {
        Node *node = new Node{value, nullptr};

        if (!head)
        {
            head = tail = node;
        }
        else
        {
            tail->next = node;
            tail = node;
        }
    }

    // Поиск
    Node *find(T value)
    {
        Node *current = head;
        while (current)
        {
            if (current->data == value)
                return current;
            current = current->next;
        }
        return nullptr;
    }

    // Вставка после элемента
    bool insert_after(T key, T value)
    {
        Node *p = find(key);
        if (!p)
            return false;

        Node *node = new Node{value, p->next};
        p->next = node;

        if (p == tail)
            tail = node;

        return true;
    }

    // Удаление
    bool remove(T key)
    {
        Node *current = head;
        Node *prev = nullptr;

        while (current && current->data != key)
        {
            prev = current;
            current = current->next;
        }

        if (!current)
            return false;

        if (current == head)
        {
            head = head->next;
            if (current == tail)
                tail = head;
        }
        else
        {
            prev->next = current->next;
            if (current == tail)
                tail = prev;
        }

        delete current;
        return true;
    }

    // Вывод
    void print() const
    {
        Node *current = head;
        while (current)
        {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    // Деструктор
    ~List()
    {
        while (head)
        {
            Node *tmp = head;
            head = head->next;
            delete tmp;
        }
    }
};

struct Bus
{
    int number;    // номер автобуса
    string driver; // ФИО водителя
    int route;     // номер маршрута

    // реализация оператора "=="(для сравнения по номеру)
    bool operator==(const Bus &other) const
    {
        return number == other.number;
    }
};

// перегрузка оператора "<<" для вывода Bus
ostream &operator<<(ostream &os, const Bus &b)
{
    os << "Bus number: " << b.number
       << ", driver: " << b.driver
       << ", route: " << b.route;
    return os;
}

int main()
{
    List<Bus> park;  // автобусы в парке
    List<Bus> route; // автобусы на маршруте

    // Начальные данные
    park.push_back({1, "Ivanov I.I.", 10});
    park.push_back({2, "Petrov P.P.", 15});
    park.push_back({3, "Sidorov S.S.", 20});

    cout << "Buses in the park:\n";
    park.print();

    // Выезд автобуса из парка
    int num;
    cout << "\nEnter the bus number for departure: ";
    cin >> num;

    Bus key{num, "", 0};

    auto busNode = park.find(key);
    if (busNode)
    {
        route.push_back(busNode->data);
        park.remove(key);
    }
    else
    {
        cout << "The bus was not found in the park\n";
    }

    // Вывод
    cout << "\nIn the park:\n";
    park.print();

    cout << "\nOn the route:\n";
    route.print();

    // Возвращение автобуса в парк
    cout << "\nEnter the bus number for return: ";
    cin >> num;

    key = {num, "", 0};

    busNode = route.find(key);
    if (busNode)
    {
        park.push_back(busNode->data);
        route.remove(key);
    }
    else
    {
        cout << "Bus not found on route\n";
    }

    // Вывод
    cout << "\nIn the park:\n";
    park.print();

    cout << "\nOn the route:\n";
    route.print();

    _getch();
    return 0;
}
