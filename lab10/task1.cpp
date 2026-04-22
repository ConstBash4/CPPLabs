#include <iostream>
#include <conio.h>
using namespace std;

struct Node
{
    int d;
    Node *next;
};

//-
Node *first(int d);
void add(Node **pend, int d);
Node *find(Node *const pbeg, int i);
int remove(Node **pbeg, Node **pend, int key);
Node *insert(Node *const pbeg, Node **pend, int key, int d);
//-

// Формирование первого элемента списка
Node *first(int d)
{
    Node *pv = new Node;
    pv->d = d;
    pv->next = 0;
    return pv;
}

// Добавление в конец списка
void add(Node **pend, int d)
{
    Node *pv = new Node;
    pv->d = d;
    pv->next = 0;
    (*pend)->next = pv;
    *pend = pv;
}

// Поиск элемента по ключу
Node *find(Node *const pbeg, int d)
{
    Node *pv = pbeg;
    while (pv)
    {
        if (pv->d == d)
            break;
        pv = pv->next;
    }
    return pv;
}

// Удаление элемента
int remove(Node **pbeg, Node **pend, int key)
{
    Node *p = *pbeg;
    Node *prev = NULL;

    while (p && p->d != key)
    {
        prev = p;
        p = p->next;
    }

    if (!p)
        return 0;

    if (p == *pbeg) // удаляем первый
    {
        *pbeg = p->next;
        if (p == *pend)
            *pend = *pbeg;
    }
    else
    {
        prev->next = p->next;
        if (p == *pend)
            *pend = prev;
    }

    delete p;
    return 1;
}

// Вставка элемента
Node *insert(Node *const pbeg, Node **pend, int key, int d)
{
    Node *pkey = find(pbeg, key);
    if (!pkey)
        return 0;

    Node *pv = new Node;
    pv->d = d;

    pv->next = pkey->next;
    pkey->next = pv;

    if (pkey == *pend)
        *pend = pv;

    return pv;
}

int main()
{
    // Формирование первого элемента списка
    Node *pbeg = first(1);
    // Список заканчивается, едва начавшись
    Node *pend = pbeg;
    // Добавление в конец списка четырех элементов 2,3,4,5
    for (int i = 2; i < 6; i++)
        add(&pend, i);
    // Вставка элемента 200 после элемента 2
    insert(pbeg, &pend, 2, 200);
    // Удаление элемента 5
    if (!remove(&pbeg, &pend, 5))
        cout << "not found";
    Node *pv = pbeg;
    while (pv) // Вывод списка на экран
    {
        cout << pv->d << ' ';
        pv = pv->next;
    }
    _getch();
    return 0;
}
