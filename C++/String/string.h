#ifndef STRING_H
#define STRING_H

#include <cstring>
#include <algorithm>
#include <ostream>

class String {
public:
    String();
    ~String();
    String(char str);
    String(const char* str);
    std::size_t length() const;
    char* c_str() const;
    friend std::ostream& operator<<(std::ostream& os, const String& rhs);
    String& operator+=(const String& rhs);
    friend String operator+(String& lhs, const String& rhs);
    friend bool operator==(const String& lhs, const String& rhs);   
    char& operator[](std::size_t index);
    const char& operator[](std::size_t index) const;
private:
   char* m_data;
   std::size_t m_length; 
};

#endif // STRING_H