#include <iostream>

using namespace std;

// Демонстрация перекрытия невиртуального метода.
// При обращении через Base* вызывается метод базового класса,
// а через Derived* - метод производного класса.
class Base {
public:
    void Show() {
        cout << "Show_Base()\n";
    }
    virtual ~Base() {
        cout << "~Base()\n";
    }
};

class Derived : public Base {
public:
    void Show() {
        cout << "Show_Derived()\n";
    }
    ~Derived() override {
        cout << "~Derived()\n";
    }
};

int main()
{
    Base* d1 = new Derived();
    d1->Show();
    delete d1;

    Derived* d2 = new Derived();
    d2->Show();
    delete d2;
}


