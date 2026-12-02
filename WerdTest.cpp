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

TEST(WerdTest, same_word_distance) {
  Werd game("bob");
  ASSERT_EQ( 0, game.distance("bob") );
}

TEST(WerdTest, diff_word_but_same_length_distance) {
  Werd game("rob");
  ASSERT_EQ( 1, game.distance("bob") );
}

TEST(WerdTest, diff_word_lengths_distance) {
  Werd game("bob");
  ASSERT_EQ( 3, game.distance("bobandrob") );
}

TEST(WerdTest, same_numbers_distance) {
  Werd game("123456789");
  ASSERT_EQ( 0, game.distance("123456789") );
}

TEST(WerdTest, diff_numbers_distance) {
  Werd game("193459711");
  ASSERT_EQ( 4, game.distance("123456789") );
}

TEST(WerdTest, diff_all_chars_distance) {
  Werd game("234897DSAJ39847__)@!';;,.?");
  ASSERT_EQ( 5, game.distance("23r897rSAJ39r47__)r!';;,.r") );
}

TEST(WerdTest, same_all_chars_distance) {
  Werd game("234897DSAJ39847__)@!';;,.?");
  ASSERT_EQ( 0, game.distance("234897DSAJ39847__)@!';;,.?") );
}

TEST(WerdTest, same_spaces_distance) {
  Werd game("            ");
  ASSERT_EQ( 0, game.distance("            ") );
}

TEST(WerdTest, same_underscores_distance) {
  Werd game("___________________________________________________________________");
  ASSERT_EQ( 0, game.distance("___________________________________________________________________") );
}

TEST(WerdTest, guess_way_bigger_distance) {
  Werd game("");
  ASSERT_EQ( 0, game.distance("jijrj23849(*UASD*(nqui12983123[];',,.))") );
}

TEST(WerdTest, guess_way_smaller_distance) {
  Werd game("123456789PQO$@#*!&^@)!*$.,.;");
  ASSERT_EQ( 28, game.distance("") );
}

TEST(WerdTest, test_two_guesses) {
  Werd game("bob");
  game.guess("rob");
  game.distance("job");
  ASSERT_EQ( 2, game.guesses() );
}

TEST(WerdTest, test_zero_guesses) {
  Werd game("bob");
  ASSERT_EQ( 0, game.guesses() );
}

TEST(WerdTest, test_more_guesses_than_chars_in_secret) {
  Werd game("bob");
  game.guess("rob");
  game.guess("job");
  game.guess("job");
  game.guess("job");
  ASSERT_EQ( 3, game.guesses() );
}

TEST(WerdTest, test_guesses_of_differing_length_than_secret) {
  Werd game("bob");
  game.guess("jaa_______ob");
  game.guess("jaaoaaaaaaaaa");
  game.guess("aaaob1232913712937");
  game.guess("aaaob1232913712937");
  game.guess("aaaob1232913712937");
  game.guess("aaaob1232913712937");
  game.guess("aaaob1232913712937");
  game.guess("aaaob1232913712937");
  ASSERT_EQ( 0, game.guesses() );
}

TEST(WerdTest, test_many_guesses_of_varying_sizes) {
  Werd game("1231231238124897");
  game.guess("1231231238124897");
  game.guess("2123");
  game.guess("92219021");
  game.guess("1231231238224827");
  game.guess("aaaob1232913712937");
  game.guess("aaaob1232913712937");
  game.guess("aaaob1232913712937");
  game.guess("aaaob1232913712937");
  ASSERT_EQ( 2, game.guesses() );
}

TEST(WerdTest, test_empty_string_guesses) {
  Werd game("");
  game.guess("");
  game.guess("");
  game.guess("");
  game.guess("");
  ASSERT_EQ( 0, game.guesses() );
}

TEST(WerdTest, test_one_char_string_guesses) {
  Werd game("1");
  game.guess("1");
  game.guess("1");
  game.guess("1");
  game.guess("1");
  ASSERT_EQ( 1, game.guesses() );
}