#include "managers/UndoManager.h"

namespace cardgame {

void UndoManager::clear() {
    _undoRecords.clear();
}

void UndoManager::push(const UndoModel& undoModel) {
    _undoRecords.push_back(undoModel);
}

bool UndoManager::pop(UndoModel& output) {
    if (_undoRecords.empty()) {
        return false;
    }

    output = _undoRecords.back();
    _undoRecords.pop_back();
    return true;
}

bool UndoManager::canUndo() const {
    return !_undoRecords.empty();
}

}  // namespace cardgame
