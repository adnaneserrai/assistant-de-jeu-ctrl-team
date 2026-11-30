#include <gtest/gtest.h>

extern "C" 
{
#include <input.h>
}

TEST(ParseInt, Numbers)
{
    int n = 0;
    EXPECT_TRUE(parseInt( "12", &n));
    EXPECT_EQ(n, 12);

    EXPECT_TRUE(parseInt("-5", &n));
    EXPECT_EQ(n, -5);

    EXPECT_TRUE(parseInt("12\n", &n));
    EXPECT_EQ(n, 12);
}

TEST(ParseInt, Letters)
{
    int n = 999;
    EXPECT_FALSE(parseInt ("abc", &n));
    EXPECT_EQ(n, 999);

    EXPECT_FALSE(parseInt ("12abc", &n) );
    EXPECT_EQ(n, 999);

    EXPECT_FALSE(parseInt ("", &n ));
    EXPECT_EQ(n, 999);
}

