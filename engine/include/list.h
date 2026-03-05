#pragma once
#include "object.h"
#include "renderable.h"

#include <glm/glm.hpp>
#include <string>
#include <memory>
#include "engine_exports.h"

/**
 * @class List
 * @brief A container for managing and rendering a collection of scene graph nodes.
 *
 * The `List` class provides functionality to store, manage, and render multiple `Node` objects.
 * It supports operations such as adding, removing, and searching for nodes by ID or name.
 *
 * This class inherits from `Object` and `Renderable`, allowing it to integrate seamlessly
 * into the scene graph and rendering pipeline.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API List : public Object, public Renderable {
public:
    /**
     * @brief Constructs an empty List.
     */
    List();

    /**
     * @brief Destructor for the List class.
     */
    ~List();

    /**
     * @brief Move constructor (default).
     *
     * Transfers ownership of the internal data from another `List`.
     *
     * @param other The `List` to move from.
     */
    List(List&&) noexcept;

    /**
     * @brief Move assignment operator (default).
     *
     * Transfers ownership of the internal data from another `List`.
     *
     * @param other The `List` to move from.
     * @return A reference to the current `List` instance.
     */
    List& operator=(List&&) noexcept;

    /**
     * @brief Adds a node to the list.
     *
     * @param node The node to add.
     */
    void addEntry(Node* node);

    /**
     * @brief Removes a node from the list by its ID.
     *
     * @param id The ID of the node to remove.
     * @return True if the node was successfully removed, false otherwise.
     */
    bool removeEntry(int id);

    /**
     * @brief Renders all nodes in the list.
     *
     * This method iterates through all nodes in the list and calls their `render` methods.
     *
     * @param transform The transformation matrix to apply.
     * @param data Optional additional rendering data.
     */
    void render(const glm::mat4& transform, void* data) override;

    /**
     * @brief Clears all nodes from the list.
     */
    void clear();

    /**
     * @brief Retrieves a node by its index in the list.
     *
     * @param index The index of the node.
     * @return A pointer to the node, or nullptr if the index is out of range.
     */
    Node* getObject(int index) const;

    /**
     * @brief Retrieves a node by its ID.
     *
     * @param id The ID of the node.
     * @return A pointer to the node, or nullptr if no node with the given ID exists.
     */
    Node* getObjectById(int id) const;

    /**
     * @brief Retrieves a node by its name.
     *
     * @param name The name of the node.
     * @return A pointer to the node, or nullptr if no node with the given name exists.
     */
    Node* getObjectByName(const std::string& name) const;

    /**
     * @brief Retrieves all nodes whose names contain a specific substring.
     *
     * @param name The substring to search for in node names.
     * @return A vector of pointers to matching nodes.
     */
    std::vector<Node*> getObjectsByNameContaining(const std::string& name) const;

    /**
     * @brief Retrieves the number of nodes in the list.
     *
     * @return The number of nodes.
     */
    int size() const;

private:
    class Impl; /**< Forward declaration for the Pimpl idiom. */
    std::unique_ptr<Impl> pimpl; /**< Pointer to the implementation. */
};
