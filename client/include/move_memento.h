#pragma once
#include "node.h"

/**
 * @class MoveMemento
 * @brief Stores the state of a chess move for undo and redo operations.
 *
 * The `MoveMemento` class is used to capture and store the state of a move,
 * including the piece being moved, its source node, and its destination node.
 */
class MoveMemento {
public:
   /**
    * @brief Constructs a MoveMemento with the specified move details.
    *
    * @param piece Pointer to the piece being moved.
    * @param source Pointer to the source node of the move.
    * @param destination Pointer to the destination node of the move.
    */
   MoveMemento(Node* piece, Node* source, Node* destination)
      : piece(piece), source(source), destination(destination) {}

   /**
    * @brief Retrieves the piece involved in the move.
    *
    * @return A pointer to the piece being moved.
    */
   Node* getPiece() const { return piece; }

   /**
    * @brief Retrieves the source node of the move.
    *
    * @return A pointer to the source node.
    */
   Node* getSource() const { return source; }

   /**
    * @brief Retrieves the destination node of the move.
    *
    * @return A pointer to the destination node.
    */
   Node* getDestination() const { return destination; }

private:
   Node* piece;       /**< Pointer to the piece being moved. */
   Node* source;      /**< Pointer to the source node of the move. */
   Node* destination; /**< Pointer to the destination node of the move. */
};
