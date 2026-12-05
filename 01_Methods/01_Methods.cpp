#include <iostream>

using namespace std;

//  Method overriding : in the first case, the inherited method is called, while in the second, the overriding method is called.
class Base {
public:
    void Show() {
        cout << "Show_Base()\n";
    }
};

class Derived : public Base {
public:
    void Show() {
        cout << "Show_Derived()\n";
    }
};

int main()
{
    Base* d1 = new Derived();
    d1->Show();
    Derived* d2 = new Derived();
    d2->Show();
}


