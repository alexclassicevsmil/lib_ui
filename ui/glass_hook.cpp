#include "ui/glass_hook.h"

#include <QtGui/QPainter>
#include <QtWidgets/QWidget>
#include <QtCore/QVariant>

namespace Ui {
namespace {

constexpr auto kSurfaceProperty = "glassSurface";

GlassHooks &Hooks() {
	static auto result = GlassHooks();
	return result;
}

} // namespace

void SetGlassHooks(GlassHooks hooks) {
	Hooks() = std::move(hooks);
}

bool GlassActive() {
	return Hooks().fill != nullptr;
}

void MarkGlassSurface(not_null<QWidget*> widget) {
	widget->setProperty(kSurfaceProperty, true);
}

bool OverGlass(not_null<const QWidget*> widget) {
	if (!GlassActive()) {
		return false;
	}
	for (auto parent = widget->parentWidget();
		parent;
		parent = parent->parentWidget()) {
		if (parent->property(kSurfaceProperty).toBool()) {
			return true;
		}
	}
	return false;
}

void PaintGlassFill(
		QPainter &p,
		not_null<const QWidget*> widget,
		const QRect &rect,
		const QColor &color) {
	const auto &fill = Hooks().fill;
	if (fill && fill(p, widget, rect, color)) {
		return;
	}
	p.fillRect(rect, color);
}

void PaintGlassOutline(
		QPainter &p,
		const QRect &rect,
		int radius,
		const QColor &bg) {
	if (const auto &outline = Hooks().outline) {
		outline(p, rect, radius, bg);
	}
}

} // namespace Ui
