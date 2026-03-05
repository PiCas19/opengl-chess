#pragma once
#include <string>
#include <glm/glm.hpp>
#include "engine_exports.h"

/**
 * @class Object
 * @brief Represents a base class for all objects in the engine.
 *
 * The `Object` class provides fundamental properties such as a unique ID and a name.
 * All objects in the engine inherit from this class to ensure consistent identification
 * and naming.
 *
 * This class is designed to be non-copyable to enforce unique IDs for each object.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API Object {
public:
   /**
    * @brief Default constructor for the Object class.
    *
    * Automatically generates a unique ID for the object.
    */
   Object();

   /**
    * @brief Constructs an Object with a specified name.
    *
    * @param name The name of the object.
    */
   Object(const std::string& name);

   /**
    * @brief Virtual destructor for the Object class.
    */
   virtual ~Object() = default;

   /**
    * @brief Deleted copy constructor.
    *
    * Ensures that objects cannot be copied to maintain unique IDs.
    */
   Object(const Object&) = delete;

   /**
    * @brief Deleted copy assignment operator.
    *
    * Ensures that objects cannot be copied to maintain unique IDs.
    */
   Object& operator=(const Object&) = delete;

   /**
    * @brief Move constructor (default).
    */
   Object(Object&&) noexcept = default;

   /**
    * @brief Move assignment operator (default).
    */
   Object& operator=(Object&&) noexcept = default;

   /**
    * @brief Retrieves the unique ID of the object.
    *
    * @return The unique ID as an unsigned integer.
    */
   inline unsigned int getId() const { return id; }

   /**
    * @brief Retrieves the name of the object.
    *
    * @return The name of the object as a string.
    */
   inline std::string getName() const { return name; }

   /**
    * @brief Sets the name of the object.
    *
    * @param name The new name of the object.
    */
   inline void setName(const std::string& name) { this->name = name; }

private:
   static unsigned int counter; /**< A static counter to generate unique IDs. */
   unsigned int id; /**< The unique ID of the object. */
   std::string name; /**< The name of the object. */
};
