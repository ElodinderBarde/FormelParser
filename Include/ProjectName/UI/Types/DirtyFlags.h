#pragma once

namespace Messerli::UI::Types {
/// <summary>
/// Represents the dirty state of various UI components.
/// Dirty flags indicate which parts of the UI need to be redrawn or updated.
/// </summary>
struct DirtyFlags {
    bool header = false;  // Titel / Eingabefeld
    bool menu = false;    // Hauptmenue
    bool history = false; // Rechenweg
    bool tree = false;    // AST-Baum
    bool full = false;    // Hard-Redraw (selten)
    bool solution = false;

    bool AnyDirty() const
    {
        return header || menu || history || tree;
    }
    void Reset()
    {
        header = false;
        menu = false;
        history = false;
        tree = false;
        full = false;
        solution = false;
    }
    void Initialize()
    {
        header = true;
        menu = true;
        history = true;
        tree = true;
        full = true;
        solution = false;
    }
};

} // namespace Messerli::UI::Types
