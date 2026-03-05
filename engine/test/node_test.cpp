#include "node_test.h"
#include "node.h"
#include <iostream>
#include <memory>

namespace test {

    /**
     * @brief Tests the constructors of the TestNode class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_constructors() {
        TestNode node1;
        assert(node1.getParent() == nullptr);
        assert(node1.getNumberOfChildren() == 0);
        assert(node1.getLocalMatrix() == glm::mat4(1.0f));

        std::string testName = "TestNode";
        TestNode node2(testName);
        assert(node2.getName() == testName);
        assert(node2.getParent() == nullptr);
        assert(node2.getNumberOfChildren() == 0);

        return true;
    }

    /**
     * @brief Tests move operations of the TestNode class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_move_operations() {
        TestNode node1("Original");
        node1.setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(1.0f)));
        auto child = std::make_unique<TestNode>("Child");
        node1.addChild(std::move(child));

        TestNode node2(std::move(node1));
        assert(node2.getName() == "Original");
        assert(node2.getNumberOfChildren() == 1);
        assert(node2.getLocalMatrix() != glm::mat4(1.0f));

        TestNode node3;
        node3 = std::move(node2);
        assert(node3.getName() == "Original");
        assert(node3.getNumberOfChildren() == 1);

        return true;
    }

    /**
     * @brief Tests parent-child operations in the Node class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_parent_child_operations() {
        TestNode parent("Parent");
        auto child1 = std::make_unique<TestNode>("Child1");
        auto child2 = std::make_unique<TestNode>("Child2");

        Node* child1Ptr = child1.get();
        parent.addChild(std::move(child1));
        assert(parent.getNumberOfChildren() == 1);
        assert(parent.getChildAt(0) == child1Ptr);
        assert(child1Ptr->getParent() == &parent);

        parent.addChild(std::move(child2));
        assert(parent.getNumberOfChildren() == 2);
        auto removed = parent.removeChild(parent.getChildAt(0));
        assert(parent.getNumberOfChildren() == 1);
        assert(removed->getParent() == nullptr);

        return true;
    }

    /**
     * @brief Tests search operations in the Node class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_search_operations() {
        TestNode root("Root");
        auto child1 = std::make_unique<TestNode>("Child");
        auto child2 = std::make_unique<TestNode>("Child");

        Node* child1Ptr = child1.get();
        Node* child2Ptr = child2.get();

        root.addChild(std::move(child1));
        root.addChild(std::move(child2));

        Node* found = root.findById(child1Ptr->getId());
        assert(found == child1Ptr);

        std::vector<Node*> foundNodes = root.findByName("Child");
        assert(foundNodes.size() == 2);
        return true;
    }

    /**
     * @brief Tests matrix operations in the Node class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_matrix_operations() {
        TestNode node("Matrix");

        glm::mat4 translation = glm::translate(glm::mat4(1.0f), glm::vec3(1.0f, 2.0f, 3.0f));
        node.setLocalMatrix(translation);
        assert(node.getLocalMatrix() == translation);

        TestNode parent("Parent");
        auto child = std::make_unique<TestNode>("Child");
        TestNode* childPtr = child.get();

        glm::mat4 parentTranslation = glm::translate(glm::mat4(1.0f), glm::vec3(1.0f));
        glm::mat4 childTranslation = glm::translate(glm::mat4(1.0f), glm::vec3(2.0f));

        parent.setLocalMatrix(parentTranslation);
        child->setLocalMatrix(childTranslation);
        parent.addChild(std::move(child));

        glm::mat4 finalMatrix = childPtr->getFinalMatrix();
        assert(finalMatrix == parentTranslation * childTranslation);

        return true;
    }

    /**
     * @brief Tests child management in the Node class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_children_management() {
        TestNode parent("Parent");

        assert(parent.getNumberOfChildren() == 0);

        auto child = std::make_unique<TestNode>("Child");
        Node* childPtr = child.get();
        parent.addChild(std::move(child));
        assert(parent.getNumberOfChildren() == 1);
        assert(parent.getChildAt(0) == childPtr);

        assert(parent.getChildAt(-1) == nullptr);
        assert(parent.getChildAt(1) == nullptr);

        const auto& children = parent.getChildren();
        assert(children.size() == 1);
        assert(children[0].get() == childPtr);

        return true;
    }

    /**
     * @brief Tests the cloning functionality of the Node class.
     * @return true if the test passes, false otherwise.
     */
    bool test_node_clone() {
        TestNode original("Original");
        original.setLocalMatrix(glm::translate(glm::mat4(1.0f), glm::vec3(1.0f)));
        auto child = std::make_unique<TestNode>("Child");
        original.addChild(std::move(child));

        std::unique_ptr<Node> cloned(original.clone());
        assert(cloned->getName() == original.getName());
        assert(cloned->getLocalMatrix() == original.getLocalMatrix());
        assert(cloned->getId() != original.getId());

        return true;
    }

    /**
     * @brief Runs all node-related tests.
     * @return true if all tests pass, false otherwise.
     */
    bool run_node_tests() {
        bool all_passed = true;
        try {
            std::cout << "Running Node tests...\n";

            all_passed &= test_node_constructors();
            std::cout << "Constructor tests passed\n";

            all_passed &= test_node_move_operations();
            std::cout << "Move operations tests passed\n";

            all_passed &= test_node_parent_child_operations();
            std::cout << "Parent-child operations tests passed\n";

            all_passed &= test_node_search_operations();
            std::cout << "Search operations tests passed\n";

            all_passed &= test_node_matrix_operations();
            std::cout << "Matrix operations tests passed\n";

            all_passed &= test_node_children_management();
            std::cout << "Children management tests passed\n";

            all_passed &= test_node_clone();
            std::cout << "Clone operations tests passed\n";

            if (all_passed) {
                std::cout << "\nAll Node tests passed successfully!\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Test failed with exception: " << e.what() << std::endl;
            return false;
        }

        return all_passed;
    }

}
