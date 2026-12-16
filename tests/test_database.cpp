#include <gtest/gtest.h>

#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "database.h"

namespace {

Student make_student(int id, const std::string& email) {
    return Student{id, "Test", "Student", "CSE", email};
}

const Student* find_student(const std::vector<Student>& students, int id) {
    for (const auto& student : students) {
        if (student.id == id) {
            return &student;
        }
    }
    return nullptr;
}

}  // namespace

class DatabaseTest : public ::testing::Test {
protected:
    void SetUp() override {
        db.connect();
        db.create_schema();
        cleanup();
    }

    void TearDown() override { cleanup(); }

    // Test rows use IDs >= 900000 so real data is never touched.
    void cleanup() {
        pqxx::work txn(db.connection());
        txn.exec("DELETE FROM students WHERE id >= 900000");
        txn.commit();
    }

    Database db;
};

TEST_F(DatabaseTest, AddedStudentAppearsInList) {
    db.add_student(make_student(900001, "t1@test.local"));
    const auto students = db.list_students();
    const Student* found = find_student(students, 900001);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->email, "t1@test.local");
}

TEST_F(DatabaseTest, DuplicateIdIsRejected) {
    db.add_student(make_student(900001, "t1@test.local"));
    EXPECT_THROW(db.add_student(make_student(900001, "t2@test.local")),
                 std::runtime_error);
}

TEST_F(DatabaseTest, DuplicateEmailIsRejected) {
    db.add_student(make_student(900001, "t1@test.local"));
    EXPECT_THROW(db.add_student(make_student(900002, "t1@test.local")),
                 std::runtime_error);
}

TEST_F(DatabaseTest, UpdateChangesOnlyGivenFields) {
    db.add_student(make_student(900001, "t1@test.local"));
    std::map<std::string, std::string> fields = {{"email", "new@test.local"}};
    db.update_student(900001, fields);

    const auto students = db.list_students();
    const Student* found = find_student(students, 900001);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->email, "new@test.local");
    EXPECT_EQ(found->name, "Test");
}

TEST_F(DatabaseTest, UpdateUnknownStudentThrows) {
    std::map<std::string, std::string> fields = {{"name", "X"}};
    EXPECT_THROW(db.update_student(900099, fields), std::runtime_error);
}

// "department" is applied first, then "email" violates the UNIQUE
// constraint. The whole transaction must roll back.
TEST_F(DatabaseTest, FailedUpdateIsRolledBack) {
    db.add_student(make_student(900001, "t1@test.local"));
    db.add_student(make_student(900002, "t2@test.local"));

    std::map<std::string, std::string> fields = {
        {"department", "EEE"}, {"email", "t1@test.local"}};
    EXPECT_THROW(db.update_student(900002, fields), std::runtime_error);

    const auto students = db.list_students();
    const Student* found = find_student(students, 900002);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->department, "CSE");
    EXPECT_EQ(found->email, "t2@test.local");
}

TEST_F(DatabaseTest, DeleteRemovesStudent) {
    db.add_student(make_student(900001, "t1@test.local"));
    db.delete_student(900001);
    const auto students = db.list_students();
    EXPECT_EQ(find_student(students, 900001), nullptr);
}

TEST_F(DatabaseTest, DeleteUnknownStudentThrows) {
    EXPECT_THROW(db.delete_student(900099), std::runtime_error);
}
