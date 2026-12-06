#include <iostream>

using namespace std;

// Демонстрация проверки принадлежности объекта классу
// с помощью classname(), isA() и dynamic_cast.
class Base {
public:
    // classname() возвращает название фактического класса объекта.
    virtual string classname() {
        return "Base";
    }
    // isA() проверяет принадлежность объекта указанному классу,
    // включая базовые классы.
    virtual bool isA(string classname) {
        return (classname == "Base");
    }
    virtual ~Base() {
        cout << "~Base()\n";
    }
};

class Derived1 : public Base {
public:
    string classname() override {
        return "Derived1";
    }
    bool isA(string classname) override{
        if (Base::isA(classname)) {
            return true;
        }
        return (classname == "Derived1");
    }
    void Method1() {
        cout << "Method1_Derived\n";
    }
    ~Derived1() {
        cout << "~Derived1()\n";
    }
};

class Derived2 : public Base {
public:
    string classname() override{
        return "Derived2";
    }
    bool isA(string classname) override {
        if (Base::isA(classname)) {
            return true;
        }
        return (classname == "Derived2");
    }
    void Method2() {
        cout << "Method2_Derived\n";
    }
    ~Derived2() {
        cout << "~Derived2()\n";
    }
};

int main()
{
    Base* d1 = new Derived1();

    // Ручная проверка типа перед приведением с помощью static_cast.
    if (d1->isA("Derived1")) {
        Derived1* d1_sc = static_cast<Derived1*> (d1);
        d1_sc->Method1();
    }

    if (d1->isA("Derived2")) {
        Derived2* d1_sc2 = static_cast<Derived2*> (d1);
        d1_sc2->Method2();
    }

    // Безопасное приведение типов с помощью dynamic_cast.
    // При неудачном приведении указателя возвращается nullptr.
    Derived1* d1_dc = dynamic_cast<Derived1*> (d1);
    if (d1_dc != nullptr) {
        d1_dc->Method1();
    }

    Derived2* d1_dc2 = dynamic_cast<Derived2*> (d1);
    if (d1_dc2 != nullptr) {
        d1_dc2->Method2();
    }

    cout << d1->classname() << endl;
    cout << d1->isA("Base") << endl;
    cout << d1->isA("Derived1") << endl;
    cout << d1->isA("Derived2") << endl;

    Base* d2 = new Derived2();

    Derived1* d2_dc = dynamic_cast<Derived1*> (d2);
    if (d2_dc != nullptr) {
        d2_dc->Method1();
    }

    Derived2* d2_dc2 = dynamic_cast<Derived2*> (d2);
    if (d2_dc2 != nullptr) {
        d2_dc2->Method2();
    }

    cout << d2->classname() << endl;
    cout << d2->isA("Base") << endl;
    cout << d2->isA("Derived1") << endl;
    cout << d2->isA("Derived2") << endl;

    delete d1;
    delete d2;
}

