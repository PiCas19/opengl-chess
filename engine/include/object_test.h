#pragma once
#include "object.h"
#include <cassert>
#include <string>

namespace test {

    /**
     * @class TestObject
     * @brief Test class that inherits from the Object class.
     *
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
    bool test_object_default_constructor();

    /**
     * @brief Tests the named constructor of the TestObject class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_named_constructor();

    /**
     * @brief Tests the move operations of the TestObject class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_move_operations();

    /**
     * @brief Tests the ID generation mechanism in the Object class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_id_generation();

    /**
     * @brief Tests name-related operations in the Object class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_name_operations();

    /**
     * @brief Tests handling of multiple instances of the Object class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_multiple_instances();

    /**
     * @brief Tests inheritance behavior of the Object class in the TestObject class.
     * @return true if the test passes, false otherwise.
     */
    bool test_object_inheritance();

    /**
     * @brief Runs all tests related to the Object and TestObject classes.
     * @return true if all tests pass, false otherwise.
     */
    bool run_object_tests();
}
