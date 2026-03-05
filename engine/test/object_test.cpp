/**
 * @file test_object.h
 * @brief Declaration of the TestObject class and related test functions.
 */

#pragma once
#include "object.h"
#include <cassert>
#include <string>
#include <iostream>

namespace test {

    /**
     * @class TestObject
     * @brief Test class that inherits from the Object class.
     */
    class TestObject : public Object {
    public:
        /**
         * @brief Default constructor.
         */
        TestObject() : Object() {}

        /**
         * @brief Constructor with a specified name.
         * @param name Name of the object.
         */
        TestObject(const std::string& name) : Object(name) {}

        /**
         * @brief Default destructor.
         */
        ~TestObject() override = default;

        /**
         * @brief Move constructor.
         */
        TestObject(TestObject&&) noexcept = default;

        /**
         * @brief Move assignment operator.
         * @return Reference to the assigned object.
         */
        TestObject& operator=(TestObject&&) noexcept = default;
    };

    /**
     * @brief Tests the default constructor of the TestObject class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_default_constructor() {
        TestObject obj;
        assert(obj.getId() > 0);
        assert(obj.getName().empty());
        return true;
    }

    /**
     * @brief Tests the named constructor of the TestObject class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_named_constructor() {
        std::string testName = "TestObject";
        TestObject obj(testName);
        assert(obj.getId() > 0);
        assert(obj.getName() == testName);
        return true;
    }

    /**
     * @brief Tests the move operations of the TestObject class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_move_operations() {
        TestObject obj1("Original");
        unsigned int originalId = obj1.getId();
        std::string originalName = obj1.getName();

        TestObject obj2(std::move(obj1));
        assert(obj2.getId() == originalId);
        assert(obj2.getName() == originalName);

        TestObject obj3;
        obj3 = std::move(obj2);
        assert(obj3.getId() == originalId);
        assert(obj3.getName() == originalName);

        return true;
    }

    /**
     * @brief Tests the ID generation mechanism in the Object class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_id_generation() {
        TestObject obj;
        assert(obj.getId() > 0);
        return true;
    }

    /**
     * @brief Tests name-related operations in the Object class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_name_operations() {
        TestObject obj("Initial");
        std::string testName = "TestObject";
        obj.setName(testName);
        assert(obj.getName() == testName);

        obj.setName("");
        assert(obj.getName().empty());
        return true;
    }

    /**
     * @brief Tests handling of multiple instances of the Object class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_multiple_instances() {
        TestObject obj1;
        TestObject obj2;
        assert(obj1.getId() != obj2.getId());
        assert(obj2.getId() > obj1.getId());
        return true;
    }

    /**
     * @brief Tests inheritance behavior of the Object class in the TestObject class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_inheritance() {
        TestObject testObj("Test");
        Object* basePtr = &testObj;

        assert(basePtr->getId() == testObj.getId());
        assert(basePtr->getName() == testObj.getName());

        static_assert(!std::is_copy_constructible_v<TestObject>,
                     "TestObject should not be copy constructible");
        static_assert(!std::is_copy_assignable_v<TestObject>,
                     "TestObject should not be copy assignable");

        static_assert(std::is_move_constructible_v<TestObject>,
                     "TestObject should be move constructible");
        static_assert(std::is_move_assignable_v<TestObject>,
                     "TestObject should be move assignable");

        return true;
    }

    /**
     * @brief Runs all tests related to the Object and TestObject classes.
     * @return true if all tests pass, false otherwise.
     */
    bool run_object_tests() {
        bool all_passed = true;
        try {
            std::cout << "Running Object tests...\n";

            all_passed &= test_object_default_constructor();
            std::cout << "Default constructor test passed\n";

            all_passed &= test_object_named_constructor();
            std::cout << "Named constructor test passed\n";

            all_passed &= test_object_move_operations();
            std::cout << "Move operations test passed\n";

            all_passed &= test_object_id_generation();
            std::cout << "ID generation test passed\n";

            all_passed &= test_object_name_operations();
            std::cout << "Name operations test passed\n";

            all_passed &= test_object_multiple_instances();
            std::cout << "Multiple instances test passed\n";

            all_passed &= test_object_inheritance();
            std::cout << "Inheritance and polymorphism test passed\n";

            if (all_passed) {
                std::cout << "\nAll Object tests passed successfully!\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Test failed with exception: " << e.what() << std::endl;
            return false;
        }

        return all_passed;
    }

}
