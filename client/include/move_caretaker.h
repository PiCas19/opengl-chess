#pragma once
#include "move_memento.h"
#include <stack>
#include <memory>

/**
 * @class Caretaker
 * @brief Manages undo and redo operations using the Memento design pattern.
 *
 * The Caretaker stores a history of moves (mementos) and allows navigation
 * through this history to undo and redo actions.
 */
class Caretaker {
public:
   /**
    * @brief Saves a move into the undo stack.
    *
    * Adds a new move memento to the undo stack and clears the redo stack.
    *
    * @param move A unique pointer to the MoveMemento to save.
    */
   void saveMove(std::unique_ptr<MoveMemento> move) {
      undoStack.push(std::move(move));
      while (!redoStack.empty()) {
         redoStack.pop();
      }
   }

   /**
    * @brief Undoes the last move.
    *
    * Transfers the last move from the undo stack to the redo stack.
    *
    * @return A unique pointer to the undone MoveMemento, or `nullptr` if no moves are available.
    */
   std::unique_ptr<MoveMemento> undo() {
      if (undoStack.empty()) return nullptr;
      auto move = std::move(undoStack.top());
      undoStack.pop();
      redoStack.push(std::make_unique<MoveMemento>(*move));
      return move;
   }

   /**
    * @brief Redoes the last undone move.
    *
    * Transfers the last move from the redo stack back to the undo stack.
    *
    * @return A unique pointer to the redone MoveMemento, or `nullptr` if no moves are available.
    */
   std::unique_ptr<MoveMemento> redo() {
      if (redoStack.empty()) return nullptr;
      auto move = std::move(redoStack.top());
      redoStack.pop();
      undoStack.push(std::make_unique<MoveMemento>(*move));
      return move;
   }

   /**
    * @brief Checks if an undo operation is possible.
    *
    * @return `true` if the undo stack is not empty, `false` otherwise.
    */
   bool canUndo() const { return !undoStack.empty(); }

   /**
    * @brief Checks if a redo operation is possible.
    *
    * @return `true` if the redo stack is not empty, `false` otherwise.
    */
   bool canRedo() const { return !redoStack.empty(); }

private:
   std::stack<std::unique_ptr<MoveMemento>> undoStack; /**< Stack for storing undoable moves. */
   std::stack<std::unique_ptr<MoveMemento>> redoStack; /**< Stack for storing redoable moves. */
};
