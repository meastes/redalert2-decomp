// SPDX-License-Identifier: GPL-3.0-or-later
#include "assets/MapPreparation.hpp"
#include <stdexcept>

namespace ra2 {
TileSweepCursor prepareMapCells(int width, std::span<const int> slots,
    std::span<MapPreparationCell> cells, const MapPreparationServices& services) {
    if (!services.initializeLighting || !services.recalculate)
        throw std::invalid_argument("Map preparation requires lighting and Cell services");
    for (const auto& cell : cells)
        if (cell.attachedTag || cell.attributes.overlay != -1)
            throw std::invalid_argument("Map preparation tag/overlay profile is unrecovered");

    auto cursor = resetTileSweepCursor(width);
    const auto visit = [&]() {
        const int index = advanceTileSweepCursor(cursor, width, slots);
        if (services.visit) services.visit(index);
        if (index < -1 || (index >= 0 && std::size_t(index) >= cells.size()))
            throw std::invalid_argument("Missing map preparation cell");
        return index;
    };
    const auto store = [&](int index, MapPreparationField field, std::uint32_t value) {
        if (services.store) services.store(index, field, value);
    };
    // Complete first pass precedes lighting/recalculation of any cell.
    for (int index; (index = visit()) != -1;) {
        auto& flags = cells[std::size_t(index)].attributes.input.flags;
        flags &= 0xFFCFFFFFu;
        store(index, MapPreparationField::Flags, flags);
    }
    cursor = resetTileSweepCursor(width);
    for (int index; (index = visit()) != -1;) {
        auto& cell = cells[std::size_t(index)];
        cell.field30 = 0;
        store(index, MapPreparationField::Field30, 0);
        services.initializeLighting(index);
        cell.attributes.input.flags &= 0xFFFDFFFFu;
        store(index, MapPreparationField::Flags, cell.attributes.input.flags);
        // The actual resource child returns zero for overlay==-1. Tags and
        // wall-owner work are absent in this supported ordinary initial state.
        services.recalculate(index, -1);
    }
    return cursor;
}
}
