#include "object.h"

/**
 * @brief Static counter for generating unique IDs.
 *
 * This counter is incremented each time a new `Object` is created to ensure
 * that every object has a unique ID.
 */
unsigned int Object::counter = 0;

/**
 * @brief Default constructor for the Object class.
 *
 * Automatically generates a unique ID for the object using the static counter.
 */
Object::Object() : id(++counter) {}

/**
 * @brief Constructs an Object with a specified name.
 *
 * This constructor assigns a name to the object and generates a unique ID.
 *
 * @param name The name of the object.
 */
Object::Object(const std::string& name) : name(name), id(++counter) {}
