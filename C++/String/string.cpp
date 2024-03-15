#include "string.h"

std::ostream& operator<<(std::ostream& os, const String& str){
    os << str.m_data;
    return os;
}

String::String() : m_length{0}{
    m_data = new char[1];
    m_data[0] = '\0';
}

String::~String(){
    delete[] m_data;
    m_length = -1;
}

String::String(char str) : m_length(1){
    m_data = new char[2];
    m_data[0] = str;
    m_data[1] = '\0';
}

String::String(const char* str){
    if (!str){
        m_length = -1;
        m_data = new char[1];
    }
    m_length = strlen(str);
    m_data = new char[m_length + 1];
    std::copy_n(str, m_length, m_data);
    m_data[m_length] = '\0';
}

std::size_t String::length() const {
    return m_length;
}