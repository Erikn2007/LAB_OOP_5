#include <iostream>
#include <memory>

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

void SP1(Base* base) {
    base->Show();
}

void SP2(unique_ptr<Base> base) {
    base->Show();
}

unique_ptr<Base> SP3() {
    unique_ptr<Base> base = make_unique<Base>();
    return base;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    {
        unique_ptr<Base> obj = make_unique<Base>();
    }
    cout << "Конец блока\n";

    unique_ptr<Base> obj1 = make_unique<Base>();
    unique_ptr<Base> obj2 = move(obj1);
    if (obj1 == nullptr) {
        cout << "Теперь obj1 пуст\n";
    }
    obj2->Show();

    SP1(obj2.get());

    unique_ptr<Base> obj3 = make_unique<Base>();
    SP2(move(obj3));

    unique_ptr<Base> obj4 = SP3();
}
