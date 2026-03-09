#include "string/string.h"

std::ostream& operator<<(std::ostream& os, const String& rhs){
    os << rhs.c_str();
    return os;
}

String operator+(String& lhs, const String& rhs) {
   lhs += rhs;
   return lhs;
}

bool operator==(const String& lhs, const String& rhs){
    return lhs.m_length == rhs.m_length 
        && std::equal(lhs.m_data, lhs.m_data + lhs.m_length, rhs.m_data);
}

void swap(String& lhs, String& rhs) noexcept {
    std::swap(lhs.m_length, rhs.m_length);
    std::swap(lhs.m_data, rhs.m_data);
}

String& String::operator+=(const String& rhs){
    std::size_t total_len = m_length + rhs.length();
    char* buff = new char[total_len + 1];

    std::copy_n(m_data, m_length, buff);
    std::copy_n(rhs.c_str(), rhs.length(), buff + m_length);
    buff[total_len] = '\0';

    delete[] m_data;
    m_data = buff;
    m_length = total_len;
    return *this;
}

char& String::operator[](std::size_t index){
    if(index > m_length){
        throw std::out_of_range("Index out of range");
    }
    return m_data[index];
}

const char& String::operator[](std::size_t index) const {
    return String::operator[](index);
}

String& String::operator=(String rhs) noexcept {
    /* using copy-and-swap idiom */
    swap(*this, rhs);
    return *this;
}

/* initializer list inside an initializer list */
String::String() : m_length{0}, m_data{new char[1]{}} {}

/* default value for char is \0 */
String::String(char str) : m_length{1}, m_data{new char[2]{str}} {}

String::String(const char* str){
    if (!str){
        m_length = 0;
        m_data = new char[1]{};
        return;
    }
    m_length = std::strlen(str);
    m_data = new char[m_length + 1];
    std::copy_n(str, m_length, m_data);
    m_data[m_length] = '\0';
}

String::String(const String& rhs) : m_length{rhs.m_length}, m_data{new char[rhs.length() + 1]}{
    std::copy_n(rhs.m_data, rhs.m_length, m_data);
    m_data[rhs.m_length] = '\0';
}
String::~String(){
    delete[] m_data; // deallocate the array!
    m_length = -1;
}

/* initialize via default constructor, possible since C++11 */
String::String(String&& rhs) noexcept : String() {
    swap(*this, rhs);
}

std::size_t String::length() const {
    return m_length;
}

const char* String::c_str() const noexcept {
    return m_data;
}
