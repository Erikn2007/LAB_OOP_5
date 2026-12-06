#include <iostream>

using namespace std;

// Демонстрация виртуальных методов и виртуальных деструкторов.
// Виртуальный метод позволяет вызывать реализацию производного класса
// даже при обращении к объекту через указатель базового класса.
// Виртуальный деструктор обеспечивает правильное уничтожение объекта.
class Base {
public:
    virtual void Show() {
        cout << "Show_Base()\n";
    }
    virtual ~Base() {
        cout << "~Base()\n";
    }
};

class Derived : public Base {
public:
    void Show() override {
        cout << "Show_Derived()\n";
    }
    ~Derived() {
        cout << "~Derived()\n";
    }
};

int main()
{
    Base* d1 = new Derived();
    d1->Show();
    delete d1;
}
