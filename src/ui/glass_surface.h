// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-FileCopyrightText: 2026 LingmoOS Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <optional>

#include "ui/geometry.h"
#include "ui/painter.h"

namespace Lingmo::ui {

// How a glass surface is being touched, which is all the material needs to
// know about the control: the rest of a control's state is its own.
struct GlassSurfaceState
{
    bool enabled = true;
    bool pressed = false;
    // 0 at rest, 1 fully hovered.
    double hover = 0;
    // An accent edge in place of the light one, for a surface that has the
    // keyboard or an open popup. Drawn instead of the edge, not over it.
    std::optional<Color> accent;
};

// A lifted glass surface. What fills it is the frame behind it, blurred
// (Painter::drawBackdrop), under a tint faint enough that text on top stays
// legible; a shadow outside the shape separates it from the page, and the edge
// is light with a direction and no contour. Where the window has no copy of
// the frame — no offscreen surface, or a platform that paints none — it falls
// back to `fallback` as a solid fill, and that path is an approximation rather
// than the material.
//
// One function for every surface of this kind: a button, a combo box trigger
// and a row that lifts are the same material, and a difference between them
// should be a difference of state, not of drawing code.
void paintGlassSurface(Painter& painter, const RectF& bounds, double radius, Corners corners,
                       const GlassSurfaceState& state, Color fallback);

} // namespace Lingmo::ui
