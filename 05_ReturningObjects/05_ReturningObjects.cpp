#include <iostream>

using namespace std;

class Base {
public:
    Base() {
        cout << "Base()\n";
    }
    Base(Base* obj) {
        cout << "Base(Base* obj)\n";
    }
    Base(const Base& obj) {
        cout << "Base(const Base& obj)\n";
    }
    virtual void Show() {
        cout << "Show_Base()\n";
    }
    virtual ~Base() {
        cout << "~Base()\n";
    }
};

Base func1() {
    static Base base1;
    cout << "func1()\n";
    return base1;
}

Base* func2() {
    static Base base2;
    cout << "func2()\n";
    return &base2;
}

Base& func3() {
    static Base base3;
    cout << "func3()\n";
    return base3;
}

Base func4() {
    Base* base4 = new Base();
    cout << "func4()\n";
    return *base4;
}

Base* func5() {
    Base* base5 = new Base();
    cout << "func5()\n";
    return base5;
}

Base& func6() {
    Base* base6 = new Base();
    cout << "func6()\n";
    return *base6;
}

int main()
{
    Base obj1 = func1();
    Base* obj2 = func2();
    obj2->Show();
    Base& obj3 = func3();
    obj3.Show();
    Base obj4 = func4();
    Base* obj5 = func5();
    Base& obj6 = func6();

    delete obj5;
    delete &obj6;
} 

