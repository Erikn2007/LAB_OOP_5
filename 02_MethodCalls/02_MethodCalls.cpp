#include <iostream>

using namespace std;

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
    d1->Method1();
    d1->Method2();
    delete d1;
}

