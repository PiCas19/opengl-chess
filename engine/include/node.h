#pragma once
#include "object.h"
#include <glm/glm.hpp>
#include <vector>
#include <string>
#include <memory>
#include "engine_exports.h"

/**
 * @class Node
 * @brief Represents a node in the scene graph.
 *
 * The `Node` class is a fundamental building block for creating a hierarchical scene graph.
 * Each node can have a parent, multiple children, and a transformation matrix defining
 * its local and global position, rotation, and scale.
 *
 * Nodes can be used to represent objects, groups, or other logical entities in a 3D scene.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API Node : public Object {
public:
   /**
    * @brief Default constructor for a Node.
    */
   Node();

   /**
    * @brief Constructs a Node with a specified name.
    *
    * @param name The name of the node.
    */
   Node(const std::string& name);

   /**
    * @brief Destructor for the Node class.
    */
   ~Node() override;

   /**
    * @brief Move constructor.
    *
    * Transfers ownership of the node's data.
    */
   Node(Node&&) noexcept;

   /**
    * @brief Move assignment operator.
    *
    * Transfers ownership of the node's data.
    *
    * @return A reference to the current Node.
    */
   Node& operator=(Node&&) noexcept;

   /**
    * @brief Adds a child node to this node.
    *
    * @param child A unique pointer to the child node to add.
    */
   void addChild(std::unique_ptr<Node> child);

   /**
    * @brief Removes a child node.
    *
    * @param child A pointer to the child node to remove.
    * @return A unique pointer to the removed child node, or nullptr if not found.
    */
   std::unique_ptr<Node> removeChild(Node* child);

   /**
    * @brief Finds a node by its ID in the subtree rooted at this node.
    *
    * @param id The ID of the node to find.
    * @return A pointer to the node if found, or nullptr otherwise.
    */
   Node* findById(int id);

   /**
    * @brief Finds all nodes by name in the subtree rooted at this node.
    *
    * @param name The name of the nodes to find.
    * @return A vector of pointers to nodes matching the name.
    */
   std::vector<Node*> findByName(const std::string& name);

   /**
    * @brief Creates a deep copy of the node.
    *
    * This method clones the node, including its children, but not its parent.
    *
    * @return A pointer to the cloned node.
    */
   virtual Node* clone() const;

   /**
    * @brief Retrieves the parent node of this node.
    *
    * @return A pointer to the parent node, or nullptr if the node has no parent.
    */
   inline Node* getParent() const { return parent; }

   /**
    * @brief Retrieves the list of child nodes.
    *
    * @return A const reference to a vector of unique pointers to child nodes.
    */
   inline const std::vector<std::unique_ptr<Node>>& getChildren() const { return children; }

   /**
    * @brief Retrieves the number of child nodes.
    *
    * @return The number of child nodes.
    */
   inline int getNumberOfChildren() const {
      return static_cast<int>(children.size());
   }

   /**
    * @brief Retrieves a child node at a specified index.
    *
    * @param index The index of the child node.
    * @return A pointer to the child node, or nullptr if the index is out of bounds.
    */
   inline Node* getChildAt(int index) const {
      return (index >= 0 && index < static_cast<int>(children.size())) ? children[index].get() : nullptr;
   }

   /**
    * @brief Retrieves the local transformation matrix of the node.
    *
    * @return The local transformation matrix.
    */
   glm::mat4 getLocalMatrix() const;

   /**
    * @brief Retrieves the final transformation matrix of the node.
    *
    * This matrix combines the node's local transformation with the transformations
    * of its ancestors in the scene graph.
    *
    * @return The final transformation matrix.
    */
   glm::mat4 getFinalMatrix();

   /**
    * @brief Sets the parent node of this node.
    *
    * @param newParent A pointer to the new parent node.
    */
   void setParent(Node* newParent);

   /**
    * @brief Sets the local transformation matrix of the node.
    *
    * @param matrix The new local transformation matrix.
    */
   void setLocalMatrix(const glm::mat4& matrix);

private:
   glm::mat4 localMatrix{1.0f}; /**< The local transformation matrix. */
   Node* parent{nullptr}; /**< A pointer to the parent node. */
   std::vector<std::unique_ptr<Node>> children; /**< The list of child nodes. */

   class Impl; /**< Forward declaration for the Pimpl idiom. */
   std::unique_ptr<Impl> pImpl; /**< Pointer to the implementation. */
};
