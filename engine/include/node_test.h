#pragma once
#include "node.h"
#include <cassert>
#include <string>
#include <glm/gtc/matrix_transform.hpp>

namespace test {

    /**
     * @class TestNode
     * @brief Test class that inherits from the Node class.
     */
    class TestNode : public Node {
    public:
        /**
         * @brief Default constructor.
         */
        TestNode() : Node() {}

        /**
         * @brief Constructor with a specified name.
         * @param name Name of the node.
         */
        TestNode(const std::string& name) : Node(name) {}

        /**
         * @brief Default destructor.
         */
        ~TestNode() override = default;

        /**
         * @brief Creates a clone of the node.
         * @return A pointer to the cloned node.
         */
        Node* clone() const override {
            TestNode* cloned = new TestNode(getName());
            cloned->setLocalMatrix(getLocalMatrix());
            return cloned;
        }

        /**
         * @brief Move constructor.
         */
        TestNode(TestNode&&) noexcept = default;

        /**
         * @brief Move assignment operator.
         * @return Reference to the assigned object.
         */
        TestNode& operator=(TestNode&&) noexcept = default;
    };

    /**
     * @brief Tests the constructors of the TestNode class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_constructors();

    /**
     * @brief Tests the move operations of the TestNode class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_move_operations();

    /**
     * @brief Tests parent-child relationships in the Node class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_parent_child_operations();

    /**
     * @brief Tests search operations in the Node class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_search_operations();

    /**
     * @brief Tests matrix operations in the Node class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_matrix_operations();

    /**
     * @brief Tests child management in the Node class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_children_management();

    /**
     * @brief Tests the cloning functionality of the Node class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_clone();

    /**
     * @brief Runs all tests related to the Node and TestNode classes.
     * @return true if all tests pass, false otherwise.
     */
    bool run_node_tests();

}
