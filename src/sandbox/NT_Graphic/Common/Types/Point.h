#pragma once
#include "../../NTPreprocessor.h"

namespace NT_GRAPHICS{
	struct Point {
		Point() = default;
		Point(float _x, float _y) : x(_x), y(_y) {}

		void X(float _x) {
			x = _x;
		}
		void Y(float _y) {
			y = _y;
		}

		float X() const {
			return x;
		}
		float Y() const {
			return y;
		}

		bool operator==(const Point& o) const {
			return (
				this->x == o.x &&
				this->y == o.y
				);
		}

		bool operator!=(const Point& o) const {
			return !(*this == o);
		}

	private:
		float x = 0;
		float y = 0;
	};
}