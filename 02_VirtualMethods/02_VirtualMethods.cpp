#include <iostream>

using namespace std;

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
