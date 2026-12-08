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
    Base(Base& obj) {
        cout << "Base(Base& obj)\n";
    }
    virtual void Show() {
        cout << "Show_Base()\n";
    }
    virtual ~Base() {
        cout << "~Base()\n";
    }
};

class Desc : public Base {
public:
    Desc() {
        cout << "Desc()\n";
    }
    Desc(Desc* obj) : Base(obj) {
        cout << "Desc(Desc* obj)\n";
    }
    Desc(Desc& obj) : Base(obj) {
        cout << "Desc(Desc& obj)\n";
    }
    void Show() override {
        cout << "Show_Desc\n";
    }
    void OnlyDesc() {
        cout << "OnlyDesc\n";
    }
    ~Desc() {
        cout << "~Desc()\n";
    }
};

// Передача объекта по значению.
// Создаётся отдельная копия объекта, возможна срезка производной части.
void func1(Base obj) {
    cout << "func1\n";
    obj.Show();

    Desc* d = dynamic_cast<Desc*>(&obj);

    if (d != nullptr) {
        d->OnlyDesc();
    }
    else {
        cout << "Это не Desc\n";
    }
}

// Передача объекта через указатель.
// Копирование объекта не происходит, сохраняется его фактический тип.
void func2(Base* obj) {
    cout << "func2\n";
    obj->Show();
    Desc* d = dynamic_cast<Desc*> (obj);
    if (d != nullptr) {
        d->OnlyDesc();
    }
    else {
        cout << "Это не Desc\n";
    }
}

// Передача объекта по ссылке.
// Объект не копируется, сохраняется возможность виртуального вызова методов.
void func3(Base& obj) {
    cout << "func3\n";
    obj.Show();
    try {
        Desc& d = dynamic_cast<Desc&> (obj);
        d.OnlyDesc();
    }
    catch (const exception& e) {
        cout << e.what() << "\n";
    }
}

// Создание объектов Base и Desc и проверка работы функций
// при передаче объектов разными способами.
int main()
{
    setlocale(LC_ALL, "Russian");

    Base* base1 = new Base();
    Base* base2 = new Base(base1);
    Base* base3 = new Base(*base1);

    func1(*base1);
    func2(base1);
    func3(*base1);

    delete base1;
    delete base2;
    delete base3;

    Desc* desc1 = new Desc();
    Desc* desc2 = new Desc(desc1);
    Desc* desc3 = new Desc(*desc1);

    func1(*desc1);
    func2(desc1);
    func3(*desc1);

    delete desc1;
    delete desc2;
    delete desc3;
}

