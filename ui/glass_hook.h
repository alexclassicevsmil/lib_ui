// Frosted glass hooks: the app decides how glass is painted,
// the toolkit only asks for it when it draws menus and boxes.
#pragma once

#include "base/basic_types.h"

#include <QtGui/QColor>
#include <QtCore/QRect>

class QPainter;
class QWidget;

namespace Ui {

struct GlassHooks {
	// Paints blurred background under 'rect' (widget coordinates)
	// and a translucent 'tint' over it. Returns false when glass is off.
	Fn<bool(
		QPainter &p,
		not_null<const QWidget*> widget,
		const QRect &rect,
		const QColor &tint)> fill;
	// Thin edge along a rounded rect, 'bg' is the surface color.
	Fn<void(
		QPainter &p,
		const QRect &rect,
		int radius,
		const QColor &bg)> outline;
};

void SetGlassHooks(GlassHooks hooks);

[[nodiscard]] bool GlassActive();

// A surface that paints glass marks itself, so that rows inside it
// do not cover the glass with opaque backgrounds of their own.
void MarkGlassSurface(not_null<QWidget*> widget);
[[nodiscard]] bool OverGlass(not_null<const QWidget*> widget);

// Glass if enabled, plain color otherwise.
void PaintGlassFill(
	QPainter &p,
	not_null<const QWidget*> widget,
	const QRect &rect,
	const QColor &color);

void PaintGlassOutline(
	QPainter &p,
	const QRect &rect,
	int radius,
	const QColor &bg);

} // namespace Ui
