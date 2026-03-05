#include "node.h"
#include <algorithm>

/**
 * @class Node::Impl
 * @brief Internal implementation for the Node class using the Pimpl idiom.
 *
 * This class manages the internal state of a Node, including caching and updating
 * the final transformation matrix, and notifying children of changes.
 */
class Node::Impl {
public:
   /**
    * @brief Constructs the internal implementation for a Node.
    *
    * @param owner Pointer to the owning Node object.
    */
   Impl(Node* owner) : owner(owner) {}

   /**
    * @brief Marks the final matrix as dirty, requiring an update.
    */
   void setDirty() {
      finalNeedsUpdate = true;
   }

   /**
    * @brief Retrieves the local transformation matrix of the Node.
    *
    * @return The local transformation matrix as a `glm::mat4`.
    */
   glm::mat4 getLocalMatrix() const {
      return owner->localMatrix;
   }

   /**
    * @brief Retrieves the final transformation matrix of the Node.
    *
    * This matrix combines the local transformation with all parent transformations.
    *
    * @return The final transformation matrix as a `glm::mat4`.
    */
   glm::mat4 getFinalMatrix() {
      if (!finalNeedsUpdate) return cachedFinalMatrix;

      cachedFinalMatrix = owner->localMatrix;
      Node* currentParent = owner->parent;
      while (currentParent) {
         cachedFinalMatrix = currentParent->getLocalMatrix() * cachedFinalMatrix;
         currentParent = currentParent->getParent();
      }

      finalNeedsUpdate = false;
      return cachedFinalMatrix;
   }

   /**
    * @brief Notifies all child nodes of a change, marking them as dirty.
    */
   void notifyChildren() {
      for (const auto& child : owner->children) {
         child->pImpl->setDirty();
         child->pImpl->notifyChildren();
      }
   }

private:
   Node* owner; /**< Pointer to the owning Node object. */
   glm::mat4 cachedFinalMatrix{1.0f}; /**< Cached final transformation matrix. */
   bool finalNeedsUpdate{true}; /**< Flag indicating if the final matrix needs updating. */
};

// Public Node methods

Node::Node() : Object(), pImpl(std::make_unique<Impl>(this)) {}

Node::Node(const std::string& name) : Object(name), pImpl(std::make_unique<Impl>(this)) {}

Node::~Node() = default;
Node::Node(Node&&) noexcept = default;
Node& Node::operator=(Node&&) noexcept = default;

/**
 * @brief Adds a child node to the current node.
 *
 * If the child node already has a parent, it is removed from its current parent
 * before being added.
 *
 * @param child A unique pointer to the child node to add.
 */
void Node::addChild(std::unique_ptr<Node> child) {
   if (!child || child.get() == this) return;

   Node* childPtr = child.get();
   if (childPtr->getParent()) {
      childPtr->getParent()->removeChild(childPtr);
   }

   childPtr->setParent(this);
   children.push_back(std::move(child));
   pImpl->notifyChildren();
}

/**
 * @brief Removes a child node from the current node.
 *
 * @param child A pointer to the child node to remove.
 * @return A unique pointer to the removed child node, or `nullptr` if not found.
 */
std::unique_ptr<Node> Node::removeChild(Node* child) {
   if (!child) return nullptr;

   auto it = std::find_if(children.begin(), children.end(),
                          [child](const std::unique_ptr<Node>& node) {
                             return node.get() == child;
                          });

   if (it != children.end()) {
      std::unique_ptr<Node> removedChild = std::move(*it);
      children.erase(it);
      removedChild->setParent(nullptr);
      return removedChild;
   }
   return nullptr;
}

/**
 * @brief Finds a node by its ID in the subtree rooted at this node.
 *
 * @param id The ID of the node to find.
 * @return A pointer to the found node, or `nullptr` if not found.
 */
Node* Node::findById(int id) {
   if (getId() == id) return this;

   for (const auto& child : children) {
      if (Node* result = child->findById(id)) {
         return result;
      }
   }
   return nullptr;
}

/**
 * @brief Creates a deep copy of the node.
 *
 * This method clones the node, including its local matrix and all child nodes.
 *
 * @return A pointer to the cloned `Node` object.
 */
Node* Node::clone() const {
   auto cloned = std::make_unique<Node>(getName());
   cloned->localMatrix = localMatrix;

   for (const auto& child : children) {
      cloned->addChild(std::unique_ptr<Node>(child->clone()));
   }

   return cloned.release();
}

/**
 * @brief Finds all nodes with the specified name in the subtree.
 *
 * @param name The name to search for.
 * @return A vector of pointers to nodes with the matching name.
 */
std::vector<Node*> Node::findByName(const std::string& name) {
   std::vector<Node*> results;
   if (getName() == name) {
      results.push_back(this);
   }

   for (const auto& child : children) {
      auto childResults = child->findByName(name);
      results.insert(results.end(), childResults.begin(), childResults.end());
   }
   return results;
}

/**
 * @brief Retrieves the local transformation matrix of the node.
 *
 * @return The local transformation matrix as a `glm::mat4`.
 */
glm::mat4 Node::getLocalMatrix() const {
   return pImpl->getLocalMatrix();
}

/**
 * @brief Retrieves the final transformation matrix of the node.
 *
 * Combines the local matrix with the transformations of all parent nodes.
 *
 * @return The final transformation matrix as a `glm::mat4`.
 */
glm::mat4 Node::getFinalMatrix() {
   return pImpl->getFinalMatrix();
}

/**
 * @brief Sets the local transformation matrix of the node.
 *
 * This marks the node and its children as dirty, requiring a matrix update.
 *
 * @param matrix The new local transformation matrix.
 */
void Node::setLocalMatrix(const glm::mat4& matrix) {
   localMatrix = matrix;
   pImpl->setDirty();
   pImpl->notifyChildren();
}

/**
 * @brief Sets the parent of the current node.
 *
 * Updates the node's final matrix to reflect the new parent.
 *
 * @param newParent A pointer to the new parent node.
 */
void Node::setParent(Node* newParent) {
   parent = newParent;
   pImpl->setDirty();
}
