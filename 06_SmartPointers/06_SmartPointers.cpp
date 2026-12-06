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

// Функции для демонстрации работы с unique_ptr:
// получение обычного указателя через get(),
// передача владения и возвращение unique_ptr.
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

// Функции для демонстрации передачи shared_ptr по ссылке,
// по значению и возвращения из функции.
// use_count() показывает количество совместных владельцев объекта.
void SP4(shared_ptr<Base> &base) {
    cout << base.use_count() << "\n";
    base->Show();
}

void SP4_other(shared_ptr<Base> base) {
    cout << base.use_count() << "\n";
    base->Show();
}

shared_ptr<Base> SP5(shared_ptr<Base> base) {
    cout << base.use_count() << "\n";
    return base;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    // Эксперименты с unique_ptr - единоличное владение
    {
        unique_ptr<Base> obj = make_unique<Base>();
    }
    cout << "Конец блока\n";

    // Передача владения unique_ptr с помощью move().
    unique_ptr<Base> obj1 = make_unique<Base>();
    unique_ptr<Base> obj2 = move(obj1);
    if (obj1 == nullptr) {
        cout << "Теперь obj1 пуст\n";
    }
    obj2->Show();

    SP1(obj2.get());

    // Передача unique_ptr в функцию с передачей владения.
    unique_ptr<Base> obj3 = make_unique<Base>();
    SP2(move(obj3));

    unique_ptr<Base> obj4 = SP3();



    // Эксперименты с shared_ptr - совместное владение

    // Проверка совместного владения объектом и изменения use_count().
    shared_ptr<Base> obj5 = make_shared<Base>();
    {
        shared_ptr<Base> obj6 = obj5; 
        {
            shared_ptr<Base> obj7 = obj6;
            cout << obj7.use_count() << "\n";
        }
        cout << obj6.use_count() << "\n";
    }
    cout << obj5.use_count() << "\n";

    // Сравнение передачи shared_ptr по ссылке и по значению.
    shared_ptr<Base> obj8 = make_shared<Base>();
    SP4(obj8);
    SP4_other(obj8);
    cout << obj8.use_count() << "\n";

    // Возвращение shared_ptr из функции и проверка количества владельцев.
    shared_ptr<Base> ptr = make_shared<Base>();
    cout << ptr.use_count() << "\n";
    shared_ptr<Base> ptr_new = SP5(ptr);
    ptr->Show();
    cout << ptr.use_count() << "\n";
    {
        shared_ptr<Base> ptr_new_new = ptr;
        cout << ptr_new_new.use_count() << "\n";
    }
    cout << ptr.use_count() << "\n";

    // Сравнение времени жизни обычного локального объекта и unique_ptr.
    cout << "Объект еще не создан\n";
    {
        Base obj9;
        cout << "Объект создан\n";
    }
    cout << "Объект удален\n";

    cout << "Объект еще не создан\n";
    {
        unique_ptr<Base> base = make_unique<Base>();
        cout << "Объект создан\n";
    }
    cout << "Объект удален\n";
}
