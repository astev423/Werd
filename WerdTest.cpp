/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

TEST(WerdTest, correct_secret_guess) {
  Werd game("Secret");
  ASSERT_EQ( true, game.guess("Secret") );
}

TEST(WerdTest, incorrect_secret_guess) {
  Werd game("recret");
  ASSERT_EQ( false, game.guess("Secret") );
}

TEST(WerdTest, correct_number_secret_guess) {
  Werd game("347398473289475685");
  ASSERT_EQ( true, game.guess("347398473289475685") );
}

TEST(WerdTest, correct_all_chars_secret_guess) {
  Werd game("23489sfhuwi_@#(@*)#*98231892");
  ASSERT_EQ( true, game.guess("23489sfhuwi_@#(@*)#*98231892") );
}

TEST(WerdTest, zero_chars_secret_guess) {
  Werd game("");
  ASSERT_EQ( true, game.guess("") );
}

TEST(WerdTest, space_secret_guess) {
  Werd game(" ");
  ASSERT_EQ( true, game.guess(" ") );
}

TEST(WerdTest, underscore_incorrect_secret_guess) {
  Werd game("___________________");
  ASSERT_EQ( false, game.guess("_________") );
}

TEST(WerdTest, super_long_correct_guess) {
  Werd game("sdwjh7r2398jn32ueh78h398rbraifudsyfSA*Y(Y!(*#&@(*^#72191018___1u93219**$&$&$&$&$&@((*!@*(#ncjzx';'/.,.;;.[]{},))))");
  ASSERT_EQ( true, game.guess("sdwjh7r2398jn32ueh78h398rbraifudsyfSA*Y(Y!(*#&@(*^#72191018___1u93219**$&$&$&$&$&@((*!@*(#ncjzx';'/.,.;;.[]{},))))") );
}

TEST(WerdTest, super_long_incorrect_guess) {
  Werd game("sdwjh7r2398jn32aaueh78h398rbraifudsyfSA*Y(Y!(*#&@(*^#72191018___1u93219**$&$&$&$&$&@((*!@*(#ncjzx';'/.,.;;.[]{},))))");
  ASSERT_EQ( false, game.guess("sdwjh7r2398jn32ueh78h398rbraifudsyfSA*Y(Y!(*#&@(*^#72191018___1u93219**$&$&$&$&$&@((*!@*(#ncjzx';'/.,.;;.[]{},))))") );
}

