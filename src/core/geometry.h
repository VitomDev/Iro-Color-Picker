#pragma once

#include <windows.h>

namespace iro {

// Selections smaller than this in either direction are treated as accidental
// clicks and ignored.
constexpr int kMinSelectionSize = 4;

// The rectangle spanned by two drag points, in any drag direction, clamped to
// `bounds`. `right` and `bottom` are exclusive and include the end pixel.
RECT SelectionRect(POINT start, POINT end, const RECT& bounds);

bool IsUsableSelection(const RECT& rect);

// The snapshot of the virtual screen starts at the virtual screen origin, which
// is negative when monitors sit left of or above the primary one.
POINT ScreenToSnapshot(POINT screen, const RECT& virtualScreen);
RECT SnapshotToScreen(const RECT& rect, const RECT& virtualScreen);

// The magnifier and its label, all in physical pixels.
struct MagnifierSize {
    int loupe;       // Side of the square
    int labelWidth;  // What the text needs; the label is never narrower than the loupe
    int labelHeight;
    int gap;     // Between the two
    int offset;  // From the pointer
};
struct MagnifierPlacement {
    RECT loupe;
    RECT label;
    RECT both;  // Everything drawn, borders included: what to repaint
};
// Below right of the pointer, flipped when that would leave the monitor.
MagnifierPlacement PlaceMagnifier(POINT point, const RECT& monitor, const MagnifierSize& size);

}  // namespace iro
