/**
 * @file OvLight.h
 * @brief Defines the OvLight class for managing light subtypes in the rendering engine.
 */

#pragma once

 /**
  * @class OvLight
  * @brief Represents a light object with different subtypes.
  */
class OvLight
{
public:
   /**
    * @enum Subtype
    * @brief Enum representing various light subtypes.
    */
   enum class Subtype : int
   {
      OMNI = 0,           /**< Omni light type. */
      DIRECTIONAL,        /**< Directional light type. */
      SPOT,               /**< Spot light type. */
      LAST                /**< Terminator to indicate the last subtype. */
   };
};
