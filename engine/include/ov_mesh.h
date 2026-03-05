/**
 * @file OvMesh.h
 * @brief Defines the OvMesh class for managing mesh subtypes in the rendering engine.
 */

#pragma once

 /**
  * @class OvMesh
  * @brief Represents a mesh object with various subtypes.
  */
class OvMesh
{
public:
   /**
    * @enum Subtype
    * @brief Enum representing different mesh subtypes.
    */
   enum class Subtype : int
   {
      DEFAULT = 0,        /**< Default mesh type. */
      NORMALMAPPED,       /**< Normal-mapped mesh type. */
      TESSELLATED,        /**< Tessellated mesh type. */
      LAST                /**< Terminator to indicate the last subtype. */
   };
};
