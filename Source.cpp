
#include <iostream>
#include <stdexcept>
#include <initializer_list>
#include <string>

class Thirteen {
public:
    // -- синонимы типов --
    using size_type = size_t;
    using value_type = unsigned char;
    using reference = value_type&;
    using const_reference = const value_type&;

    // -- конструкторы и присваивание --
    Thirteen();
    explicit Thirteen(const size_type& n, value_type t = 0);
    Thirteen(const std::initializer_list<value_type>& t);
    Thirteen(const std::string& t);
    Thirteen(const Thirteen& other);
    Thirteen(Thirteen&& other) noexcept;
    Thirteen& operator=(const Thirteen& other);
    Thirteen& operator=(Thirteen&& other) noexcept;
    virtual ~Thirteen() noexcept;
    

    // -- операции с присваиванием --
    Thirteen& operator+=(const Thirteen& other);
    Thirteen& operator-=(const Thirteen& other);
    Thirteen& operator*=(const Thirteen& other);
    Thirteen& operator/=(const Thirteen& other);
    Thirteen& operator%=(const Thirteen& other);

    // -- дружественные функции Ц
    friend Thirteen operator+(const Thirteen& a, const Thirteen& b);
    friend Thirteen operator-(const Thirteen& a, const Thirteen& b);
    friend Thirteen operator*(const Thirteen& a, const Thirteen& b);
    friend Thirteen operator/(const Thirteen& a, const Thirteen& b);
    friend Thirteen operator%(const Thirteen& a, const Thirteen& b);
    bool operator==(const Thirteen& other) const;
    bool operator!=(const Thirteen& other) const;
    bool operator<(const Thirteen& other) const;
    bool operator<=(const Thirteen& other) const;
    bool operator>(const Thirteen& other) const;
    bool operator>=(const Thirteen& other) const;

    // -- дружественные функции ввода/вывода --
    friend std::ostream& operator<<(std::ostream& to, const Thirteen& a);
    friend std::istream& operator>>(std::istream& to, Thirteen& a);

private:
    size_type size_;
    value_type* data_;

    // -- вспомогательные функции --
    void resize(const size_type& n);
};

Thirteen::Thirteen() : size_(0), data_(nullptr) {}

Thirteen::Thirteen(const size_type& n, value_type t) : size_(n) {
    if (n <= 0) {
        throw std::invalid_argument("Invalid argument: n must be positive");
    }
    data_ = new value_type[size_];
    for (size_type i = 0; i < size_; ++i) {
        data_[i] = t;
    }
}

Thirteen::Thirteen(const std::initializer_list<value_type>& t) : size_(t.size()) {
    if (size_ <= 0) {
        throw std::invalid_argument("Invalid argument: initializer list must not be empty");
    }
    data_ = new value_type[size_];
    size_type i = 0;
    for (const auto& val : t) {
        data_[i++] = val;
    }
}

Thirteen::Thirteen(const std::string& t) : size_(t.size()) {
    if (size_ <= 0) {
        throw std::invalid_argument("Invalid argument: string must not be empty");
    }
    data_ = new value_type[size_];
    size_type i = 0;
    for (const auto& ch : t) {
        data_[i++] = ch;
    }
}

Thirteen::Thirteen(const Thirteen& other) : size_(other.size_) {
    data_ = new value_type[size_];
    for (size_type i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

Thirteen::Thirteen(Thirteen&& other) noexcept : size_(other.size_), data_(other.data_) {
    other.size_ = 0;
    other.data_ = nullptr;
}

Thirteen& Thirteen::operator=(const Thirteen& other) {
    if (&other != this) {
        if (size_ != other.size_) {
            delete[] data_;
            size_ = other.size_;
            data_ = new value_type[size_];
        }
        for (size_type i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
    return *this;
}

Thirteen& Thirteen::operator=(Thirteen&& other) noexcept {
    if (&other != this) {
        delete[] data_;
        size_ = other.size_;
        data_ = other.data_;
        other.size_ = 0;
        other.data_ = nullptr;
    }
    return *this;
}

Thirteen::~Thirteen() noexcept {
    delete[] data_;
}

Thirteen& Thirteen::operator+=(const Thirteen& other) {
    if (size_ != other.size_) {
        throw std::invalid_argument("Invalid argument: operands have different sizes");
    }
    value_type * newData = new value_type[size_];
    for (size_type i = 0; i < size_; ++i) {
        newData[i] = (data_[i] + other.data_[i]) % 13;
    }
    delete[] data_;
    data_ = newData;
    return *this;
}

Thirteen& Thirteen::operator-=(const Thirteen& other) {
    if (size_ != other.size_) {
        throw std::invalid_argument("Invalid argument: operands have different sizes");
    }
    value_type* newData = new value_type[size_];
    for (size_type i = 0; i < size_; ++i) {
        newData[i] = (data_[i] - other.data_[i] + 13) % 13;
    }
    delete[] data_;
    data_ = newData;
    return *this;
}

Thirteen& Thirteen::operator*=(const Thirteen& other) {
    if (size_ != other.size_) {
        throw std::invalid_argument("Invalid argument: operands have different sizes");
    }
    value_type* newData = new value_type[size_];
    for (size_type i = 0; i < size_; ++i) {
        newData[i] = (data_[i] * other.data_[i]) % 13;
    }
    delete[] data_;
    data_ = newData;
    return *this;
}

Thirteen& Thirteen::operator/=(const Thirteen& other) {
    if (size_ != other.size_) {
        throw std::invalid_argument("Invalid argument: operands have different sizes");
    }
    value_type* newData = new value_type[size_];
    for (size_type i = 0; i < size_; ++i) {
        if (other.data_[i] == 0) {
            throw std::invalid_argument("Invalid argument: division by zero");
        }
        newData[i] = (data_[i] / other.data_[i]) % 13;
    }
    delete[] data_;
    data_ = newData;
    return *this;
}

Thirteen& Thirteen::operator%=(const Thirteen& other) {
    if (size_ != other.size_) {
        throw std::invalid_argument("Invalid argument: operands have different sizes");
    }
    value_type* newData = new value_type[size_];
    for (size_type i = 0; i < size_; ++i) {
        if (other.data_[i] == 0) {
            throw std::invalid_argument("Invalid argument: division by zero");
        }
        newData[i] = data_[i] % other.data_[i];
    }
    delete[] data_;
    data_ = newData;
    return *this;
}

Thirteen operator+(const Thirteen& a, const Thirteen& b)
{
    Thirteen result = a;
    result += b;
    return result;
}

Thirteen operator-(const Thirteen& a, const Thirteen& b)
{
    Thirteen result = a;
    result -= b;
    return result;
}

Thirteen operator*(const Thirteen& a, const Thirteen& b)
{
    Thirteen result(a);
    result *= b;
    return result;
}

Thirteen operator/(const Thirteen& a, const Thirteen& b)
{
    Thirteen result(a);
    result /= b;
    return result;
}

Thirteen operator%(const Thirteen& a, const Thirteen& b)
{
    Thirteen result(a);
    result %= b;
    return result;
}

bool Thirteen::operator==(const Thirteen& other) const {
    if (size_ != other.size_) {
        throw std::invalid_argument("Invalid argument: operands have different sizes");
    }
    for (size_type i = 0; i < size_; ++i) {
        if (data_[i] != other.data_[i]) {
            return false;
        }
    }
    return true;
}

bool Thirteen::operator!=(const Thirteen& other) const {
    return !(*this == other);
}

bool Thirteen::operator<(const Thirteen& other) const {
    if (size_ != other.size_) {
        throw std::invalid_argument("Invalid argument: operands have different sizes");
    }
    for (size_type i = 0; i < size_; ++i) {
        if (data_[i] >= other.data_[i]) {
            return false;
        }
    }
    return true;
}

bool Thirteen::operator<=(const Thirteen& other) const {
    if (size_ != other.size_) {
        throw std::invalid_argument("Invalid argument: operands have different sizes");
    }
    for (size_type i = 0; i < size_; ++i) {
        if (data_[i] > other.data_[i]) {
            return false;
        }
    }
    return true;
}

bool Thirteen::operator>(const Thirteen& other) const {
    return !(*this <= other);
}

bool Thirteen::operator>=(const Thirteen& other) const {
    return !(*this < other);
}

std::ostream& operator<<(std::ostream& to, const Thirteen& a) {
    for (Thirteen::size_type i = 0; i < a.size_; ++i) {
        to << static_cast<int>(a.data_[i]) << " ";
    }
    return to;
}

std::istream& operator>>(std::istream& to, Thirteen& a) {
    for (Thirteen::size_type i = 0; i < a.size_; ++i) {
        int temp;
        to >> temp;
        a.data_[i] = static_cast<Thirteen::value_type>(temp);
    }
    return to;
}
int main() {
    size_t size;
    std::cout << "Enter the size of the Thirteen object: ";
    std::cin >> size;
    Thirteen a(size);
    std::cin >> a;
    std::cout << "Thirteen object a: " << a << std::endl;

    std::cout << "Enter the size of the second Thirteen object: ";
    std::cin >> size;
    Thirteen b(size);
    std::cin >> b;
    std::cout << "Thirteen object b: " << b << std::endl;

    try {
        Thirteen c = a + b;
        std::cout << "Thirteen object c (a + b): " << c << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    try {
        Thirteen d = a - b;
        std::cout << "Thirteen object d (a - b): " << d << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    try {
        Thirteen e = a * b;
        std::cout << "Thirteen object e (a * b): " << e << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    try {
        Thirteen f = a / b;
        std::cout << "Thirteen object f (a / b): " << f << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    try {
        Thirteen g = a % b;
        std::cout << "Thirteen object g (a % b): " << g << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    try {
        bool result = a == b;
        std::cout << "a == b: " << std::boolalpha << result << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    try {
        bool result = a != b;
        std::cout << "a != b: " << std::boolalpha << result << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    try {
        bool result = a < b;
        std::cout << "a < b: " << std::boolalpha << result << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    try {
        bool result = a <= b;
        std::cout << "a <= b: " << std::boolalpha << result << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    try {
        bool result = a > b;
        std::cout << "a > b: " << std::boolalpha << result << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    try {
        bool result = a >= b;
        std::cout << "a >= b: " << std::boolalpha << result << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}