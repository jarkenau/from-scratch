#include <gtest/gtest.h>
#include "string/string.h"

TEST(StringTest, StringLength){
    String str = String("abc");
    EXPECT_EQ(str.length(), 3);
}