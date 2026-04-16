#include <iostream>
#include <vector>
#include <cstring>

using namespace std;

// Абстрактный класс PaymentSystem
class PaymentSystem
{
protected:
    string account;

public:
    PaymentSystem(string acc) : account(acc) {}

    virtual void pay(double amount) = 0;

    virtual ~PaymentSystem() {}

    virtual void showInfo()
    {
        cout << "Account: " << account << endl;
    }
};

// Дочерний класс CreditCard
class CreditCard : public PaymentSystem
{
private:
    char *cardNumber;

public:
    CreditCard(string acc, const char *card)
        : PaymentSystem(acc)
    {
        size_t size = strlen(card) + 1;
        cardNumber = new char[size];
        strcpy(cardNumber, card);

        cout << "[Constructor] Allocated " << size
             << " bytes for cardNumber (" << cardNumber << ")" << endl;
    }

    ~CreditCard()
    {
        cout << "[Destructor] Releasing memory for cardNumber ("
             << (cardNumber ? cardNumber : "null") << ")" << endl;

        delete[] cardNumber;
    }

    void pay(double amount) override
    {
        cout << "Payment of " << amount
             << " using credit card " << cardNumber << endl;
    }

    void showInfo() override
    {
        cout << "[CreditCard] Account: " << account
             << ", Card: " << cardNumber << endl;
    }
};

// Дочерний класс PayPal
class PayPal : public PaymentSystem
{
public:
    PayPal(string acc) : PaymentSystem(acc) {}

    void pay(double amount) override
    {
        cout << "Payment of " << amount << " via PayPal ("
             << account << ")" << endl;
    }
};

// Дочерний класс Crypto
class Crypto : public PaymentSystem
{
private:
    string wallet;

public:
    Crypto(string acc, string walletAddr)
        : PaymentSystem(acc), wallet(walletAddr) {}

    void pay(double amount) override
    {
        cout << "Payment of " << amount << " using cryptocurrency. Wallet: "
             << wallet << endl;
    }

    void showInfo() override
    {
        cout << "[Crypto] Account: " << account
             << ", Wallet: " << wallet << endl;
    }
};

int main()
{
    int size = 3;

    // Динамический массив указателей
    PaymentSystem **systems = new PaymentSystem *[size];

    systems[0] = new CreditCard("user1", "1234-5678-9999");
    systems[1] = new PayPal("user2@mail.com");
    systems[2] = new Crypto("user3", "0xABCDEF");

    for (int i = 0; i < size; i++)
    {
        systems[i]->showInfo();
        systems[i]->pay(100.50);
        cout << "------------------" << endl;
    }

    // Очистка памяти объектов
    for (int i = 0; i < size; i++)
    {
        delete systems[i];
    }

    // Очистка массива указателей
    delete[] systems;

    return 0;
}