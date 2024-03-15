#ifndef STRING_H
#define STRING_H

#include <cstring>
#include <algorithm>
#include <iostream>

class String {
public:
    String();
    ~String();
    String(char str);
    String(const char* str);
    std::size_t length() const;
    friend std::ostream& operator<<(std::ostream& os, const String& str);
private:
   char* m_data;
   std::size_t m_length; 
};

#endif // STRING_H