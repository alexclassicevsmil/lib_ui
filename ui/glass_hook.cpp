#include "ui/glass_hook.h"

#include <QtGui/QPainter>

namespace Ui {
namespace {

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
