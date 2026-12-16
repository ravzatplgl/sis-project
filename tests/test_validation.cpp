#include <gtest/gtest.h>

#include <map>
#include <stdexcept>
#include <string>

#include "validation.h"

TEST(ValidationTest, IdMustBePositive) {
    EXPECT_TRUE(validation::is_valid_id(1));
    EXPECT_FALSE(validation::is_valid_id(0));
    EXPECT_FALSE(validation::is_valid_id(-5));
}

TEST(ValidationTest, NameAcceptsLetters) {
    EXPECT_TRUE(validation::is_valid_name("Ali"));
    EXPECT_TRUE(validation::is_valid_name("Mary Ann"));
}

TEST(ValidationTest, NameRejectsDigits) {
    EXPECT_FALSE(validation::is_valid_name("Ali1"));
}

TEST(ValidationTest, NameRejectsEmptyAndBlank) {
    EXPECT_FALSE(validation::is_valid_name(""));
    EXPECT_FALSE(validation::is_valid_name("   "));
}

TEST(ValidationTest, NameRejectsTooLong) {
    EXPECT_TRUE(validation::is_valid_name(std::string(100, 'a')));
    EXPECT_FALSE(validation::is_valid_name(std::string(101, 'a')));
}

TEST(ValidationTest, DepartmentRejectsBlank) {
    EXPECT_TRUE(validation::is_valid_department("CSE"));
    EXPECT_FALSE(validation::is_valid_department("  "));
}

TEST(ValidationTest, EmailAcceptsValidAddress) {
    EXPECT_TRUE(validation::is_valid_email("ali@school.edu"));
    EXPECT_TRUE(validation::is_valid_email("ali.yilmaz@stu.school.edu.tr"));
}

TEST(ValidationTest, EmailRejectsInvalidAddress) {
    EXPECT_FALSE(validation::is_valid_email(""));
    EXPECT_FALSE(validation::is_valid_email("alischool.edu"));
    EXPECT_FALSE(validation::is_valid_email("@school.edu"));
    EXPECT_FALSE(validation::is_valid_email("a@@school.edu"));
    EXPECT_FALSE(validation::is_valid_email("ali@school"));
    EXPECT_FALSE(validation::is_valid_email("ali@school."));
    EXPECT_FALSE(validation::is_valid_email("a li@school.edu"));
}

TEST(ValidationTest, ValidateStudentAcceptsValidStudent) {
    Student student{1001, "Ali", "Yilmaz", "CSE", "ali@school.edu"};
    EXPECT_NO_THROW(validation::validate_student(student));
}

TEST(ValidationTest, ValidateStudentRejectsBadEmail) {
    Student student{1001, "Ali", "Yilmaz", "CSE", "not-an-email"};
    EXPECT_THROW(validation::validate_student(student), std::invalid_argument);
}

TEST(ValidationTest, ValidateUpdateChecksOnlyGivenFields) {
    std::map<std::string, std::string> good = {{"email", "new@school.edu"}};
    std::map<std::string, std::string> bad = {{"email", "bad"}};
    EXPECT_NO_THROW(validation::validate_update(1, good));
    EXPECT_THROW(validation::validate_update(1, bad), std::invalid_argument);
    EXPECT_THROW(validation::validate_update(0, good), std::invalid_argument);
}
