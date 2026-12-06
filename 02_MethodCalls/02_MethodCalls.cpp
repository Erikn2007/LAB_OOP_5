#include <iostream>

using namespace std;

// Демонстрация вызова невиртуального и виртуального методов
// из методов базового класса.
class Base {
public:
    virtual void Show_vr() {
        cout << "virtual_Show_Base()\n";
    }
    void Show() {
        cout << "Show_Base()\n";
    }
    void Method1() {
        this->Show();
    }
    void Method2() {
        this->Show_vr();
    }
    virtual ~Base() {
        cout << "~Base()\n";
    }
};

class Derived : public Base {
public:
    void Show_vr() override {
        cout << "virtual_Show_Derived()\n";
    }
    void Show() {
        cout << "Show_Derived()\n";
    }
    ~Derived() {
        cout << "~Derived()\n";
    }
};

int main()
{
    Base* d1 = new Derived();
    // Вызов невиртуального метода: используется реализация Base::Show().
    d1->Method1();
    // Вызов виртуального метода: используется реализация,
    // соответствующая фактическому типу объекта.
    d1->Method2();
    delete d1;
}

