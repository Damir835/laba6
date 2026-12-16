<img width="544" height="395" alt="1" src="https://github.com/user-attachments/assets/999c882f-0160-4f39-877c-ca61c70cbb73" />
# Лабораторная работа №6

**Студент:** Касимов Дамир Анатольевич  
**Группа:** ИТ-1-2  
**Вариант:** 6

---

# Задание 1. Наследование

## Задача 6

### Текст задачи

Согласно варианту создать базовый класс и три производных класса. Базовый класс хранит общее поле `name` (строка, непустое название объекта), имеет конструктор, методы `getName` и `print`. Производные классы наследовать открыто (`public`), добавить собственные закрытые поля, конструкторы с вызовом конструктора базового класса и методы `print`, выводящие название, тип объекта и все его параметры. Реализовать в каждом производном классе метод `double value() const`, вычисляющий величину по формуле таблицы.

Вариант 6 — базовый класс «Доставка» (`Delivery`), величина — стоимость в рублях:

- Курьерская доставка: `d · p + b`
- Почтовая доставка: `m · p`
- Экспресс-доставка: `1,5 · d · p + b`

где `d` — расстояние (км); `p` — тариф за км или кг; `b` — фиксированный сбор; `m` — масса (кг).

### Алгоритм решения

Базовый класс `Delivery` объявлен в файле `delivery.h`. Он хранит закрытое поле `name_` (строка) и предоставляет конструктор `Delivery(const std::string& name)`, который проверяет непустоту названия и выбрасывает `std::invalid_argument` при ошибке. Метод `getName()` возвращает название. Метод `printName()` объявлен защищённым (`protected`) и выводит название — он используется производными классами при реализации `print()`.

Три производных класса наследуются от `Delivery` открыто:

- `CourierDelivery` — хранит `distance_`, `price_`, `fee_`; формула `value()`: `distance_ * price_ + fee_`.
- `PostalDelivery` — хранит `mass_`, `price_`; формула `value()`: `mass_ * price_`.
- `ExpressDelivery` — хранит `distance_`, `price_`, `fee_`; формула `value()`: `1.5 * distance_ * price_ + fee_`.

Каждый конструктор производного класса вызывает конструктор базового класса (`: Delivery(name)`). Метод `print()` в каждом производном классе выводит тип объекта, название (через `printName()`), все параметры и вычисленную стоимость с точностью 2 знака (`std::fixed << std::setprecision(2)`).

В функции `taskOne()` с клавиатуры вводятся по одному объекту каждого производного класса (вспомогательные функции `inputCourier()`, `inputPostal()`, `inputExpress()`), после чего вызываются методы `print()` и `value()`.

### Тестирование

<img width="604" height="637" alt="image" src="https://github.com/user-attachments/assets/9c8eb4e4-52e7-4856-b54c-ba2b4cd21676" />

<img width="477" height="779" alt="image2" src="https://github.com/user-attachments/assets/61039f0b-917a-48e8-bd0e-50701f7e2ab6" />


---

# Задание 2. Абстрактные классы и полиморфизм

## Задача 6

### Текст задачи

Изменить классы из задания 1. Сделать базовый класс абстрактным: объявить `virtual double value() const = 0;` и `virtual void print() const = 0;`, добавить открытый виртуальный деструктор. В производных классах переопределить оба метода с указанием `override`. Общий метод `getName()` сохранить. В `main` создать коллекцию `std::vector<std::unique_ptr<Base>>`, содержащую не менее шести объектов (не менее двух каждого производного класса), используя `std::make_unique`. Через указатель на базовый класс вывести сведения о каждом объекте и вычисленное значение, найти сумму значений, среднее значение и объект с максимальным значением (при равенстве — первый). Для пустой коллекции вывести сообщение, не вычислять среднее и максимум; сумма равна 0. Не использовать проверку конкретного типа, `dynamic_cast` или `switch` для выбора формулы.

### Алгоритм решения

Базовый класс `Delivery` в файле `delivery.h` изменён: методы `value()` и `print()` объявлены чисто виртуальными (`= 0`), добавлен виртуальный деструктор `virtual ~Delivery() = default;`. Таким образом, класс стал абстрактным — создать его объект напрямую нельзя. В производных классах `CourierDelivery`, `PostalDelivery`, `ExpressDelivery` оба метода переопределены с ключевым словом `override`.

Функция `processDeliveries()` принимает `const std::vector<std::unique_ptr<Delivery>>& deliveries`. Она работает только через указатель на базовый класс: вызывает `print()` и `value()` полиморфно, не проверяя конкретный тип. В одном проходе вычисляются сумма значений, среднее (только если коллекция не пуста) и объект с максимальным значением (при равенстве сохраняется первый, так как сравнение строгое `>`). Для пустой коллекции выводится сообщение, среднее и максимум не вычисляются, сумма равна 0.

В функции `taskTwo()` с клавиатуры вводятся шесть объектов (по два каждого производного класса) через `std::make_unique`, затем вызывается `processDeliveries()`. Коллекция автоматически очищается при выходе из функции (`std::unique_ptr` освобождает память).

### Тестирование

<img width="610" height="756" alt="1" src="https://github.com/user-attachments/assets/0ec478ad-003d-4d5f-9604-3684d6f5c952" />
<img width="691" height="760" alt="2" src="https://github.com/user-attachments/assets/0a267d71-521d-4842-b8a5-37785e225970" />
<img width="514" height="661" alt="3" src="https://github.com/user-attachments/assets/8d04d3bd-3d3e-4be8-9c92-b8a2ed2fc508" />
<img width="540" height="673" alt="4" src="https://github.com/user-attachments/assets/41e8d5fa-da67-442d-923b-eb836b5dfb25" />
<img width="418" height="136" alt="5" src="https://github.com/user-attachments/assets/ed0b8410-fe13-41b3-a228-6863ebbccad4" />


---

# Задание 3. Шаблоны функций

## Задача 6

### Текст задачи

Реализовать собственную шаблонную функцию `template <typename T>` согласно варианту. Входные коллекции передавать как `const std::vector<T>&`, дополнительные значения — как `const T&`. Исходные данные не изменять. Индексы считать с 0; для индексов с -1 использовать знаковый тип, для количества — `std::size_t`. Возвращаемый тип выбрать согласно результату задачи.

Вариант 6 — функция `lastIndex`: индекс последнего элемента, равного `x`; если нет — -1. Типы `T`: `int`, `double`, `std::string`.

### Алгоритм решения

Функция `lastIndex` проходит по вектору с конца к началу (цикл `for (std::size_t i = values.size(); i > 0; --i)`), сравнивая `values[i - 1] == target`. При первом совпадении возвращает `static_cast<std::ptrdiff_t>(i - 1)`. Если совпадений нет — возвращает `-1`. Возвращаемый тип `std::ptrdiff_t` — знаковый, что позволяет корректно вернуть -1.

В функции `taskThree()` тестирование выполняется на трёх типах через вспомогательные функции `testLastIndexInt()`, `testLastIndexDouble()`, `testLastIndexString()`. В каждой функции с клавиатуры вводится количество элементов (можно 0), сами элементы и искомое значение. Затем выводится результат `lastIndex()`. Для `double` используются конечные числа с точным сравнением; для `std::string` — лексикографическое сравнение.

### Тестирование

<img width="595" height="464" alt="1" src="https://github.com/user-attachments/assets/675a9910-dc93-4951-b768-6acd16cc51c3" />
<img width="690" height="622" alt="2" src="https://github.com/user-attachments/assets/c3832402-58f1-421d-8e39-f75895d74fbd" />
<img width="493" height="150" alt="3" src="https://github.com/user-attachments/assets/baf9ae1e-726f-47a6-a1fc-72934e80a01b" />
<img width="521" height="376" alt="4" src="https://github.com/user-attachments/assets/416c9618-22ce-42e4-85c2-062842027360" />


---

# Задание 4. Шаблоны классов

## Задача 6

### Текст задачи

Реализовать шаблонный класс `template <typename T>` согласно варианту. Хранить данные в закрытом поле типа `std::vector<T>`. Предусмотреть конструктор по умолчанию, методы `size`, `empty`, `print` и операции своего варианта. Индексы везде с 0. При обращении к несуществующему индексу, чтении или удалении элемента с любого конца пустого контейнера выбрасывать `std::out_of_range` и обработать в `main`. Продемонстрировать работу каждого метода на `int`, `std::string` и собственном классе `Record` с полями `id` (целое число) и `name` (строка). Для `Record` реализовать вывод через `operator<<`, равенство и порядок по `id`.

Вариант 6 — класс `Deque`: `pushFront(x)`, `pushBack(x)`, `popFront()`, `popBack()`.

### Алгоритм решения

Шаблонный класс `Deque<T>` объявлен в файле `deque.h`. Данные хранятся в закрытом поле `std::vector<T> data_`. Конструктор по умолчанию — `Deque() = default;`.

Методы:
- `size()` — возвращает `data_.size()`.
- `empty()` — возвращает `data_.empty()`.
- `pushFront(const T& value)` — вставляет элемент в начало через `data_.insert(data_.begin(), value)`.
- `pushBack(const T& value)` — добавляет элемент в конец через `data_.push_back(value)`.
- `popFront()` — если дек пуст, выбрасывает `std::out_of_range` (через `checkNotEmpty()`); иначе удаляет первый элемент через `data_.erase(data_.begin())`.
- `popBack()` — если дек пуст, выбрасывает `std::out_of_range`; иначе удаляет последний элемент через `data_.pop_back()`.
- `print()` — выводит элементы в формате `a b c` или `(дек пуст)`.

Приватный метод `checkNotEmpty()` проверяет пустоту и выбрасывает `std::out_of_range` с сообщением `"Нельзя удалить элемент из пустого дека."`.

Класс `Record` объявлен в файле `record.h`. Он хранит `id` (int) и `name` (std::string), перегружает `operator==` и `operator<` (сравнение по `id`), а также `operator<<` для вывода в формате `{id: ..., имя: ...}`. Равенство и порядок определены только по `id`.

В функции `taskFour()` шаблонная вспомогательная функция `runDequeMenu<T>()` демонстрирует работу `Deque` на трёх типах: `int`, `std::string`, `Record` (функции `taskDequeInt()`, `taskDequeString()`, `taskDequeRecord()`). Для каждого типа вводятся начальные элементы (не менее 5), затем предлагается меню операций: добавить в начало, добавить в конец, удалить из начала, удалить с конца, показать дек. При попытке удаления из пустого дека исключение `std::out_of_range` перехватывается и выводится сообщение. Дополнительно в конце `taskFour()` проверяется удаление из пустого дека `int` — исключение перехватывается.

### Тестирование

Дек int:
<img width="685" height="591" alt="1" src="https://github.com/user-attachments/assets/fe2b0371-ec0d-4f19-bc58-c1f9dc5f99e0" />
<img width="558" height="612" alt="2" src="https://github.com/user-attachments/assets/2e270c23-7396-44d0-be8e-25e0c51699da" />
<img width="600" height="734" alt="3" src="https://github.com/user-attachments/assets/4555e956-ef49-4199-b011-362da242e50a" />
<img width="531" height="523" alt="4" src="https://github.com/user-attachments/assets/65b2b1ea-7c42-4f51-a749-deeb48796328" />


Дек string

<img width="544" height="395" alt="1" src="https://github.com/user-attachments/assets/326304f4-d774-4758-9aea-8597717b9384" />
<img width="723" height="633" alt="2" src="https://github.com/user-attachments/assets/35e83d71-a83d-4d1a-87bd-4a8aa4b44766" />
<img width="720" height="517" alt="3" src="https://github.com/user-attachments/assets/ddd6e1e9-a23f-494a-ac42-f38575217b48" />
<img width="603" height="471" alt="4" src="https://github.com/user-attachments/assets/5e169726-6c61-41ed-94cc-b77c4d6d11c3" />

Дек Record

<img width="1342" height="639" alt="1" src="https://github.com/user-attachments/assets/7cd58a24-5202-42ac-b98a-656c4496bdcd" />
<img width="1183" height="390" alt="2" src="https://github.com/user-attachments/assets/191ba33c-908a-4c8b-93fc-e90dc181700b" />
<img width="1197" height="671" alt="3" src="https://github.com/user-attachments/assets/6561f62b-aa5c-4da5-b696-4738f025643f" />
<img width="1210" height="565" alt="4" src="https://github.com/user-attachments/assets/9d57bddc-6a67-4ab7-9ade-b07b031c2e94" />
<img width="714" height="315" alt="5" src="https://github.com/user-attachments/assets/80200ed9-aabe-47c4-bde5-722b78fff571" />


---

# Приложение. Структура проекта

- `delivery.h` / `delivery.cpp` — базовый абстрактный класс `Delivery` и три производных класса доставки.
- `last_index.h` — шаблон функции `lastIndex`.
- `deque.h` — шаблон класса `Deque<T>`.
- `record.h` — пользовательский класс `Record`.
- `input.h` / `input.cpp` — функции проверяемого ввода (`readLine`, `readFiniteDouble`, `readNonNegativeDouble`, `readInt`).
- `main.cpp` — меню и демонстрация всех четырёх заданий.
- `CMakeLists.txt` — конфигурация сборки (C++17, предупреждения `/W4 /utf-8` для MSVC или `-Wall -Wextra -Wpedantic` для GCC/Clang).
