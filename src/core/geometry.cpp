#include "core/geometry.h"

#include <algorithm>

namespace iro {

RECT SelectionRect(POINT start, POINT end, const RECT& bounds) {
    RECT rect{std::min(start.x, end.x), std::min(start.y, end.y), std::max(start.x, end.x) + 1,
              std::max(start.y, end.y) + 1};
    rect.left = std::clamp(rect.left, bounds.left, bounds.right);
    rect.top = std::clamp(rect.top, bounds.top, bounds.bottom);
    rect.right = std::clamp(rect.right, rect.left, bounds.right);
    rect.bottom = std::clamp(rect.bottom, rect.top, bounds.bottom);
    return rect;
}

bool IsUsableSelection(const RECT& rect) {
    return rect.right - rect.left >= kMinSelectionSize && rect.bottom - rect.top >= kMinSelectionSize;
}

POINT ScreenToSnapshot(POINT screen, const RECT& virtualScreen) {
    return {screen.x - virtualScreen.left, screen.y - virtualScreen.top};
}

RECT SnapshotToScreen(const RECT& rect, const RECT& virtualScreen) {
    return {rect.left + virtualScreen.left, rect.top + virtualScreen.top,
            rect.right + virtualScreen.left, rect.bottom + virtualScreen.top};
}

MagnifierPlacement PlaceMagnifier(POINT point, const RECT& monitor, const MagnifierSize& size) {
    constexpr int kBorder = 2;
    const int width = std::max(size.loupe, size.labelWidth);
    const int height = size.loupe + size.gap + size.labelHeight;
    int x = point.x + size.offset;
    int y = point.y + size.offset;
    int loupeX = x;
    if (x + width + kBorder > monitor.right) {
        // Both stay next to the pointer, on its left.
        x = point.x - size.offset - width;
        loupeX = x + width - size.loupe;
    }
    if (y + height + kBorder > monitor.bottom) y = point.y - size.offset - height;
    MagnifierPlacement placement;
    placement.loupe = {loupeX, y, loupeX + size.loupe, y + size.loupe};
    placement.label = {x, y + size.loupe + size.gap, x + width, y + height};
    placement.both = {x - kBorder, y - kBorder, x + width + kBorder, y + height + kBorder};
    return placement;
}

}  // namespace iro
