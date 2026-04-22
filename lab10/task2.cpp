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

int main()
{
    List<int> list;
    // Формирование первого элемента списка
    list.push_back(1);
    // Добавление в конец списка четырех элементов 2,3,4,5
    for (int i = 2; i < 6; i++)
        list.push_back(i);
    // Вставка элемента 200 после элемента 2
    list.insert_after(2, 200);
    // Удаление элемента 5
    if (!list.remove(5))
        cout << "not found";
    // Вывод списка на экран
    list.print();
    _getch();
    return 0;
}
