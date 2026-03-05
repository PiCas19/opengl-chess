#include "list.h"
#include "mesh.h"
#include "material.h"
#include "glm/gtc/type_ptr.hpp"
#include "light.h"
#include "light_directional.h"
#include "light_omnidirectional.h"
#include "light_spot.h"
#include "shadow.h"
#include <iostream>
#include <algorithm>
#include <GL/freeglut.h>
#include <list>

/**
 * @class List::Impl
 * @brief Internal implementation of the `List` class using the Pimpl idiom.
 *
 * This class manages a list of `Node` objects, providing functionality for adding,
 * removing, rendering, and searching for nodes in the list.
 */
class List::Impl {
public:
    std::list<Node*> objectsList; /**< Container for all `Node` objects. */

    /**
     * @brief Adds a node and its children to the list.
     *
     * Lights are prioritized by being added to the front of the list if their light number
     * is within the range of OpenGL light slots (`GL_LIGHT0` to `GL_LIGHT7`).
     *
     * @param root The root node to add.
     */
    void addEntry(Node* root) {
        if (!root) return;

        Light* v;
        if ((v = dynamic_cast<Light*>(root))) {
            if (v->getLightNumber() <= GL_LIGHT7)
                objectsList.push_front(root);
            else{
                std::cerr<<"Failed to add Light: "<<v->getId()<<", you can't add more than 8 lights in the scene."<<std::endl;
            }
        } else {
            objectsList.push_back(root);
        }

        for (int i = 0; i < root->getNumberOfChildren(); i++) {
            Node* child = root->getChildAt(i);
            if (child) {
                addEntry(child);
            }
        }
    }

    /**
     * @brief Retrieves a node by its name.
     *
     * @param name The name to search for.
     * @return A pointer to the node if found, or `nullptr` otherwise.
     */
    Node* getObjectByName(const std::string& name) {
        for (Node* node : objectsList) {
            if (node->getName() == name)
                return node;
        }
        return nullptr;
    }

    /**
     * @brief Retrieves all nodes whose names contain a specific substring.
     *
     * @param name The substring to search for.
     * @return A vector of pointers to matching nodes.
     */
    std::vector<Node*> getObjectsByNameContaining(const std::string& name) const {
        std::vector<Node*> result;
        for (Node* node : objectsList) {
            if (node->getName().find(name) != std::string::npos) {
                result.push_back(node);
            }
        }
        return result;
    }

    /**
     * @brief Removes a node by its ID.
     *
     * If the node is a `Light`, it is properly deleted to free resources.
     *
     * @param id The ID of the node to remove.
     * @return `true` if the node was removed, `false` otherwise.
     */
    bool removeEntryById(int id) {
        auto it = std::find_if(objectsList.begin(), objectsList.end(),
                               [id](Node* node) { return node->getId() == id; });

        if (it != objectsList.end()) {
            Node* nodeToRemove = *it;
            objectsList.erase(it);
            delete nodeToRemove;
            return true;
        }
        return false;
    }

    /**
     * @brief Renders all nodes in the list.
     *
     * Opaque objects are rendered first, followed by transparent objects.
     *
     * @param view The view matrix used for rendering.
     * @param ptr Optional additional rendering data.
     */
    void render(glm::mat4 view, void* ptr) {
        for (Node* node : objectsList) {
            if (auto renderable = dynamic_cast<Renderable*>(node)) {
                if (auto mesh = dynamic_cast<Mesh*>(renderable)) {
                    auto mat = mesh->getMaterial();
                    if (mat && mat->getAlpha() < 1.0f) continue;
                }
                renderable->render(view, ptr);
            }
        }

        for (Node* node : objectsList) {
            if (auto renderable = dynamic_cast<Renderable*>(node)) {
                if (auto mesh = dynamic_cast<Mesh*>(renderable)) {
                    auto mat = mesh->getMaterial();
                    if (mat && mat->getAlpha() < 1.0f) {
                        renderable->render(view, ptr);
                    }
                }
            }
        }
    }

    /**
     * @brief Clears all nodes from the list.
     */
    void clear() {
        objectsList.clear();
    }

    /**
     * @brief Retrieves a node by its index.
     *
     * @param index The index of the node.
     * @return A pointer to the node, or `nullptr` if the index is out of bounds.
     */
    Node* getObject(int index) {
        int counter = 0;
        for (Node* node : objectsList) {
            if (counter == index)
                return node;
            counter++;
        }
        return nullptr;
    }

    /**
     * @brief Retrieves a node by its ID.
     *
     * @param id The ID of the node.
     * @return A pointer to the node, or `nullptr` if not found.
     */
    Node* getObjectById(int id) {
        for (Node* node : objectsList) {
            if (node->getId() == id)
                return node;
        }
        return nullptr;
    }

    /**
     * @brief Retrieves the size of the list.
     *
     * @return The number of nodes in the list.
     */
    int size() const {
        return static_cast<int>(objectsList.size());
    }
};

// Public interface implementation

List::List() : pimpl(std::make_unique<Impl>()) {}

List::~List() = default;

List::List(List&&) noexcept = default;

List& List::operator=(List&&) noexcept = default;

void List::addEntry(Node* node) {
    pimpl->addEntry(node);
}

bool List::removeEntry(int id) {
    return pimpl->removeEntryById(id);
}

void List::render(const glm::mat4& transform, void* data) {
    pimpl->render(transform, data);
}

void List::clear() {
    pimpl->clear();
}

Node* List::getObject(int index) const {
    return pimpl->getObject(index);
}

Node* List::getObjectById(int id) const {
    return pimpl->getObjectById(id);
}

Node* List::getObjectByName(const std::string& name) const {
    return pimpl->getObjectByName(name);
}

std::vector<Node*> List::getObjectsByNameContaining(const std::string& name) const {
    return pimpl->getObjectsByNameContaining(name);
}

int List::size() const {
    return pimpl->size();
}
